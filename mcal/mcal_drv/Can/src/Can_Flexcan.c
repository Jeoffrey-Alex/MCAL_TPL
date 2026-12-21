/**
*   @file    Can_FlexCan.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Can - LLD module implementation.
*   @details Low Level Driver implementation.
*
*   @addtogroup CAN_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FLEXCAN
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/


#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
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
* @section Can_Flexcan_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1,#include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Can_Flexcan_c_REF_2
* Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer.
* This macro compute the address of any register by using the hardware ofsset of the controller. The address calculated as an unsigned int
* is passed to  a macro for initializing the pointer with that address. (ex: see REG_WRITE32 macro).
*
* @section Can_Flexcan_c_REF_3
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* There are different kinds of execution code sections.
*
* @section Can_Flexcan_c_REF_4
* Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable
* The code is not dynamically linked. An absolute stack address is obtained when taking the address of the near auto variable.
* A source of error in writing dynamic code is that the stack segment may be different from the data segment.
*
* @section Can_Flexcan_c_REF_6
* Violates MISRA 2004 Required Rule 17.4, Pointer arithmetic other than array indexing used
* This violation is due to the structure of the types used.
*
* @section Can_Flexcan_c_REF_7
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Can_Flexcan_c_REF_8
* Violates MISRA 2004 Required Rule 13.7, Results boolean operations whose results are maybe variant.
*
* @section Can_Flexcan_c_REF_9
* Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed between a pointer type and an integral type.
*
*
* @section Can_Flexcan_c_REF_10
* Violates MISRA 2004 Required Rule 8.7, Global variables containing the generated configuration
* shall be defined in a separate source file and can't be defined inside a function although it is accessed
* by a single function.
*
* @section Can_Flexcan_c_REF_11
* Violates MISRA 2004 Advisory Rule 12.6 , The operands of logical operators (&&, || and !) should be
* effectively Boolean. Expressions that are effectively Boolean
* should not be used as operands to operators other than (&&, ||, !, =, ==, != and ?:).
*
* @section Can_Flexcan_c_REF_12
* Violates MISRA 2004 Required Rule 10.1 , The value of an expression of integer type shall not be implicitly
* converted to a different underlying type if:
* (a) it is not a conversion to a wider integer type of the samesignedness, or
* (b) the expression is complex, or
* (c) the expression is not constant and is a function argument, or
* (d) the expression is not constant and is a return expression
*
* @section Can_Flexcan_c_REF_13
* Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed between a pointer to object type
* and a different pointer to object type.
*
* @section Can_Flexcan_c_REF_14
* Violates MISRA 2004 Required Rule 17.1 , Pointer arithmetic shall only be applied to pointers that address
* an array or array element.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Can.h"
#include "Can_IPW.h"
#include "CanIf_Cbk.h"
#include "Reg_eSys.h"
#include "Reg_eSys_Common.h"
#include "Platform_Types.h"
#include "Can_Cfg.h"
#if (CAN_DEV_ERROR_DETECT == STD_ON)
  #include "Det.h"
#endif
#if (FLEXCAN_DMA_ENABLE == STD_ON)
#include "Dma.h"
#endif
/*
* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/

#include "SchM_Can.h"
#include "Mcal.h"
#include "McalLib.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/**
* @file           Can_FlexCan.c
*/
#define CAN_FLEXCAN_VENDOR_ID_C                    212
#define CAN_FLEXCAN_MODULE_ID_C                    80
#define CAN_FLEXCAN_AR_RELEASE_MAJOR_VERSION_C     4
#define CAN_FLEXCAN_AR_RELEASE_MINOR_VERSION_C     4
#define CAN_FLEXCAN_AR_RELEASE_REVISION_VERSION_C  0
#define CAN_FLEXCAN_SW_MAJOR_VERSION_C             1
#define CAN_FLEXCAN_SW_MINOR_VERSION_C             1
#define CAN_FLEXCAN_SW_PATCH_VERSION_C             15

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/* Check if current file and CAN header file are of the same vendor */
#if (CAN_FLEXCAN_VENDOR_ID_C != CAN_FLEXCAN_VENDOR_ID_H)
    #error "Can_FlexCan.c and Can_FlexCan.h have different vendor ids"
#endif
/* Check if current file and CAN header file are of the same module */
#if (CAN_FLEXCAN_MODULE_ID_C != CAN_FLEXCAN_MODULE_ID_H)
    #error "Can_FlexCan.c and Can_FlexCan.h have different module ids"
#endif
/* Check if current file and CAN header file are of the same Autosar version */
#if ((CAN_FLEXCAN_AR_RELEASE_MAJOR_VERSION_C    != CAN_FLEXCAN_AR_RELEASE_MAJOR_VERSION_H) || \
     (CAN_FLEXCAN_AR_RELEASE_MINOR_VERSION_C    != CAN_FLEXCAN_AR_RELEASE_MINOR_VERSION_H) || \
     (CAN_FLEXCAN_AR_RELEASE_REVISION_VERSION_C != CAN_FLEXCAN_AR_RELEASE_REVISION_VERSION_H))
    #error "AutoSar Version Numbers of Can_FlexCan.c and Can_FlexCan.h are different"
#endif
/* Check if current file and CAN header file are of the same Software version */
#if ((CAN_FLEXCAN_SW_MAJOR_VERSION_C != CAN_FLEXCAN_SW_MAJOR_VERSION_H) || \
     (CAN_FLEXCAN_SW_MINOR_VERSION_C != CAN_FLEXCAN_SW_MINOR_VERSION_H) || \
     (CAN_FLEXCAN_SW_PATCH_VERSION_C != CAN_FLEXCAN_SW_PATCH_VERSION_H))
    #error "Software Version Numbers of Can_FlexCan.c and Can_FlexCan.h are different"
#endif


/* Check if current file and CAN_IPW header file are of the same vendor */
#if (CAN_FLEXCAN_VENDOR_ID_C != CAN_IPW_VENDOR_ID_H)
    #error "Can_FlexCan.c and Can_IPW.h have different vendor ids"
#endif
/* Check if current file and CAN_IPW header file are of the same module */
#if (CAN_FLEXCAN_MODULE_ID_C != CAN_IPW_MODULE_ID_H)
    #error "Can_FlexCan.c and Can_IPW.h have different module ids"
#endif
/* Check if current file and CAN_IPW header file are of the same Autosar version */
#if ((CAN_FLEXCAN_AR_RELEASE_MAJOR_VERSION_C    != CAN_IPW_AR_RELEASE_MAJOR_VERSION_H) || \
     (CAN_FLEXCAN_AR_RELEASE_MINOR_VERSION_C    != CAN_IPW_AR_RELEASE_MINOR_VERSION_H) || \
     (CAN_FLEXCAN_AR_RELEASE_REVISION_VERSION_C != CAN_IPW_AR_RELEASE_REVISION_VERSION_H))
    #error "AutoSar Version Numbers of Can_FlexCan.c and Can_IPW.h are different"
#endif
/* Check if current file and CAN_IPW header file are of the same Software version */
#if ((CAN_FLEXCAN_SW_MAJOR_VERSION_C != CAN_IPW_SW_MAJOR_VERSION_H) || \
     (CAN_FLEXCAN_SW_MINOR_VERSION_C != CAN_IPW_SW_MINOR_VERSION_H) || \
     (CAN_FLEXCAN_SW_PATCH_VERSION_C != CAN_IPW_SW_PATCH_VERSION_H))
    #error "Software Version Numbers of Can_FlexCan.c and Can_IPW.h are different"
#endif

/* Check if current file and Can.h header file are of the same vendor */
#if (CAN_FLEXCAN_VENDOR_ID_C != CAN_VENDOR_ID)
    #error "Can_FlexCan.c and Can.h have different vendor ids"
#endif
/* Check if current file and Can.h header file are of the same module */
#if (CAN_FLEXCAN_MODULE_ID_C != CAN_MODULE_ID)
    #error "Can_FlexCan.c and Can.h have different module ids"
#endif
/* Check if current file and Can.h header file are of the same Autosar version */
#if ((CAN_FLEXCAN_AR_RELEASE_MAJOR_VERSION_C    != CAN_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_FLEXCAN_AR_RELEASE_MINOR_VERSION_C    != CAN_AR_RELEASE_MINOR_VERSION) || \
     (CAN_FLEXCAN_AR_RELEASE_REVISION_VERSION_C != CAN_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Can_FlexCan.c and Can.h are different"
#endif
/* Check if current file and Can.h header file are of the same Software version */
#if ((CAN_FLEXCAN_SW_MAJOR_VERSION_C != CAN_SW_MAJOR_VERSION) || \
     (CAN_FLEXCAN_SW_MINOR_VERSION_C != CAN_SW_MINOR_VERSION) || \
     (CAN_FLEXCAN_SW_PATCH_VERSION_C != CAN_SW_PATCH_VERSION))
    #error "Software Version Numbers of Can_FlexCan.c and Can.h are different"
#endif

/*==================================================================================================
*                           LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define CAN_START_SEC_VAR_INIT_UNSPECIFIED
/* @violates @ref Can_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_c_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Can_MemMap.h"
/* PRQA S 0404,2985 ++ */
#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
FlexCan_RX_EnhanceFifo_HandleType enhanceFifoData[CAN_MAXCTRL_CONFIGURED]  = {0};
static Flexcan_Ip_MsgBuffType EnhanceDataRecv[CAN_MAXCTRL_CONFIGURED] = {0};
#if (FLEXCAN_DMA_ENABLE == STD_ON)
static Flexcan_Ip_MsgBuffType EnhanceDataDMARecv[CAN_MAXCTRL_CONFIGURED] = {0};
static Dma_XferConfig Flexcan_DmaRxXfer[CAN_MAXCTRL_CONFIGURED] = {0};
static Dma_EventsType Flexcan_DmaRxEvent[CAN_MAXCTRL_CONFIGURED] = {0};
#endif
#endif

#define CAN_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Can_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Can_c_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/

#include "Can_MemMap.h"

#define CAN_START_SEC_VAR_NO_INIT_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Can_MemMap.h"
/**
* @brief          Array holding current status/run-time configuration of individual FlexCAN controllers
* @details        Array holding current status/run-time configuration of individual FlexCAN controllers
*                 - information like Guard bits, Pre-calculated MB INT masks, Storage space for id, INT nesting level,
*                 Index of MB buffer being cancelled, Index of the first MB used for Tx , Controller Options.
*
*
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */


Can_ControllerStatusType Can_ControllerStatuses[CAN_MAXCTRL_CONFIGURED];

/**
* @brief          Variable to hold the number of tick correspond to TimeOutDuration
* @details        Variable to hold the number of tick correspond to TimeOutDuration
*
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
static uint32 Can_u32TicksDelayDuration;

#define CAN_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Can_MemMap.h"

#define CAN_START_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Can_MemMap.h"


 /**
* @brief          define number of bytes of MBs
* @details        define number of bytes of MBs
*
*/
#if (CAN_FD_MODE_ENABLE == STD_ON)
    /*maximum threshold values for DLC*/
    /* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
    static const uint8 Can_Flexcan_aDataLengthMax[CAN_FLEXCAN_NUM_VAL_DLC_U8] = {CAN_FLEXCAN_MAX_PAYLOAD8_U8,
                                                                                CAN_FLEXCAN_MAX_PAYLOAD12_U8,
                                                                                CAN_FLEXCAN_MAX_PAYLOAD16_U8,
                                                                                CAN_FLEXCAN_MAX_PAYLOAD20_U8,
                                                                                CAN_FLEXCAN_MAX_PAYLOAD24_U8,
                                                                                CAN_FLEXCAN_MAX_PAYLOAD32_U8,
                                                                                CAN_FLEXCAN_MAX_PAYLOAD48_U8,
                                                                                CAN_FLEXCAN_MAX_PAYLOAD64_U8
                                                                                };
    /*minimum threshold values for DLC*/
    /* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
    /* @violates @ref Can_Flexcan_c_REF_10 Violates MISRA 2004 Advisory Rule 8.7, Global variables containing the generated configuration */
    static const uint8 Can_Flexcan_aDataLengthMin[CAN_FLEXCAN_NUM_VAL_DLC_U8] = {CAN_FLEXCAN_MIN_PAYLOAD0_U8,
                                                                                CAN_FLEXCAN_MIN_PAYLOAD9_U8,
                                                                                CAN_FLEXCAN_MIN_PAYLOAD13_U8,
                                                                                CAN_FLEXCAN_MIN_PAYLOAD17_U8,
                                                                                CAN_FLEXCAN_MIN_PAYLOAD21_U8,
                                                                                CAN_FLEXCAN_MIN_PAYLOAD25_U8,
                                                                                CAN_FLEXCAN_MIN_PAYLOAD33_U8,
                                                                                CAN_FLEXCAN_MIN_PAYLOAD49_U8
                                                                                };
#endif

/**
* @brief          define number of filter's payload
* @details        define number of filter's payload
*
*/
#if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
    /* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
    /* @violates @ref Can_Flexcan_c_REF_10 Violates MISRA 2004 Advisory Rule 8.7, Global variables containing the generated configuration */
    static const uint8 Can_Flexcan_aNumFilter[CAN_FLEXCAN_NUM_FILT_PAYLOAD_U8] = { CAN_FLEXCAN_FILTER_PAYLOAD7_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD9_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD11_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD13_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD15_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD17_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD19_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD21_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD23_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD25_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD27_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD29_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD31_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD33_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD35_U8,
                                                                            CAN_FLEXCAN_FILTER_PAYLOAD37_U8
                                                                            };
 #endif

/**
* @brief          CAN base address array
* @details        CAN base address array
*
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
const uint32 Can_u32BaseAddress[] = {
#ifdef  AXERA_CAN_2_BASEADDR
        AXERA_CAN_2_BASEADDR,
#endif /* AXERA_CAN_2_BASEADDR CAN_A */
#ifdef  AXERA_CAN_3_BASEADDR
        AXERA_CAN_3_BASEADDR,
#endif /* AXERA_CAN_3_BASEADDR CAN_B*/
#ifdef  AXERA_CAN_4_BASEADDR
        AXERA_CAN_4_BASEADDR,
#endif /* AXERA_CAN_4_BASEADDR CAN_C*/
#ifdef  AXERA_CAN_5_BASEADDR
        AXERA_CAN_5_BASEADDR,
#endif /* AXERA_CAN_5_BASEADDR CAN_D*/
#ifdef  AXERA_CAN_6_BASEADDR
        AXERA_CAN_6_BASEADDR,
#endif /* AXERA_CAN_6_BASEADDR CAN_E*/
};


/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */

const Can_MaskFlagType Can_IflagImask[(uint8)((uint8)CAN_MAXMB_SUPPORTED >> FLEXCAN_MB_SHIFT5BIT_U8)][FLEXCAN_CONTROLLERS_NO] =
        {

                {
                   #ifdef  AXERA_CAN_2_BASEADDR
                    {
                        (AXERA_CAN_2_BASEADDR + 0x30U)//MB0~MB31 interrupt FLAG
                        ,
                        (AXERA_CAN_2_BASEADDR + 0x28U) //MB0~MB31 interrupt MASK
                    },
                   #endif
                   #ifdef  AXERA_CAN_3_BASEADDR
                    {
                        (AXERA_CAN_3_BASEADDR + 0x30U)
                        ,
                        (AXERA_CAN_3_BASEADDR + 0x28U)
                    },
                   #endif
                   #ifdef  AXERA_CAN_4_BASEADDR
                    {
                        (AXERA_CAN_4_BASEADDR + 0x30U)
                        ,
                        (AXERA_CAN_4_BASEADDR + 0x28U)
                    },
                   #endif
                   #ifdef  AXERA_CAN_5_BASEADDR
                    {
                        (AXERA_CAN_5_BASEADDR + 0x30U)
                        ,
                        (AXERA_CAN_5_BASEADDR + 0x28U)
                    },
                   #endif
                   #ifdef  AXERA_CAN_6_BASEADDR
                    {
                        (AXERA_CAN_6_BASEADDR + 0x30U)
                        ,
                        (AXERA_CAN_6_BASEADDR + 0x28U )
                    }
                   #endif
                },
            #if ((CAN_MAXMB_SUPPORTED == FLEXCAN_MB_64_U8) || (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_96_U8 ) || (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_128_U8 ))
                {
                   #ifdef  AXERA_CAN_2_BASEADDR
                    {
                        (AXERA_CAN_2_BASEADDR + 0x2CU )//MB32~MB63 interrupt FLAG
                        ,
                        (AXERA_CAN_2_BASEADDR + 0x24U )//MB32~MB63 interrupt FLAG
                    }
                   #endif
                   #ifdef  AXERA_CAN_3_BASEADDR
                   ,{
                        (AXERA_CAN_3_BASEADDR + 0x2CU )
                        ,
                        (AXERA_CAN_3_BASEADDR + 0x24U )
                    }
                   #endif
                   #ifdef  AXERA_CAN_4_BASEADDR
                   ,{
                        (AXERA_CAN_4_BASEADDR + 0x2CU )
                        ,
                        (AXERA_CAN_4_BASEADDR + 0x24U )
                    }
                   #endif
                   #ifdef  AXERA_CAN_5_BASEADDR
                   ,{
                        (AXERA_CAN_5_BASEADDR + 0x2CU )
                        ,
                        (AXERA_CAN_5_BASEADDR + 0x24U )
                    }
                   #endif
                   #ifdef  AXERA_CAN_6_BASEADDR
                   ,{
                        (AXERA_CAN_6_BASEADDR + 0x2CU )
                        ,
                        (AXERA_CAN_6_BASEADDR + 0x24U )
                    }
                   #endif
                },
            #endif
            #if  ((CAN_MAXMB_SUPPORTED == FLEXCAN_MB_96_U8 ) || (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_128_U8 ))
                {
                    #ifdef    AXERA_CAN_2_BASEADDR
                        {
                            (AXERA_CAN_2_BASEADDR + 0x74U )//MB64~MB95 interrupt FLAG
                            ,
                            (AXERA_CAN_2_BASEADDR + 0x6CU )//MB64~MB95 interrupt MASK
                        }
                    #endif
                    #ifdef    AXERA_CAN_3_BASEADDR
                       ,{
                            (AXERA_CAN_3_BASEADDR + 0x74U )
                            ,
                            (AXERA_CAN_3_BASEADDR + 0x6CU )
                        }
                    #endif
                    #ifdef    AXERA_CAN_4_BASEADDR
                       ,{
                            (AXERA_CAN_4_BASEADDR + 0x74U )
                            ,
                            (AXERA_CAN_4_BASEADDR + 0x6CU )
                        }
                    #endif
                    #ifdef    AXERA_CAN_5_BASEADDR
                       ,{
                            (AXERA_CAN_5_BASEADDR + 0x74U )
                            ,
                            (AXERA_CAN_5_BASEADDR + 0x6CU )
                        }
                    #endif
                    #ifdef    AXERA_CAN_6_BASEADDR
                       ,{
                            (AXERA_CAN_6_BASEADDR + 0x74U )
                            ,
                            (AXERA_CAN_6_BASEADDR + 0x6CU )
                        }
                    #endif
                },
            #endif
            #if  (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_128_U8 )
                {
                    #ifdef    AXERA_CAN_2_BASEADDR
                        {
                            (AXERA_CAN_2_BASEADDR + 0x70U )//MB96~MB127 interrupt FLAG
                            ,
                            (AXERA_CAN_2_BASEADDR + 0x68U )//MB96~MB127 interrupt MASK
                        }
                    #endif
                    #ifdef    AXERA_CAN_3_BASEADDR
                       ,{
                            (AXERA_CAN_3_BASEADDR + 0x70U )
                            ,
                            (AXERA_CAN_3_BASEADDR + 0x68U )
                        }
                    #endif
                    #ifdef    AXERA_CAN_4_BASEADDR
                       ,{
                            (AXERA_CAN_4_BASEADDR + 0x70U )
                            ,
                            (AXERA_CAN_4_BASEADDR + 0x68U )
                        }
                    #endif
                    #ifdef    AXERA_CAN_5_BASEADDR
                       ,{
                            (AXERA_CAN_5_BASEADDR + 0x70U )
                            ,
                            (AXERA_CAN_5_BASEADDR + 0x68U )
                        }
                    #endif
                    #ifdef    AXERA_CAN_6_BASEADDR
                       ,{
                            (AXERA_CAN_6_BASEADDR + 0x70U )
                            ,
                            (AXERA_CAN_6_BASEADDR + 0x68U )
                        }
                    #endif
                }
            #endif
    };
#define CAN_STOP_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Can_MemMap.h"


#define CAN_START_SEC_CODE
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Can_MemMap.h"


/*=================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
=================================================================================================*/
#if (CAN_LPDU_NOTIFICATION_ENABLE == STD_ON)
extern boolean CanLPduReceiveCalloutFunction(uint8 Hrh,Can_IdType CanId,uint8 CanDlc,const uint8 *CanSduPtr);
#endif
void Can_FlexCan_DisableInterrupts(uint8 u8Controller);

void Can_FlexCan_EnableInterrupts(uint8 u8Controller, const Can_ControlerDescriptorType* pCanControlerDescriptor);
#if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
static void Can_FlexCan_InitRxFiFo(uint8 Controller, uint8 u8HwOffset);
#endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */

#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
    static void Can_FlexCan_InitERFiFo(uint8 u8CtrlId, uint8 u8HwOffset);
    static void FlexCAN_RX_EnhanceFifo_Data_Init(uint8 u8CtrlId);
    static inline void FlexCAN_SetEnhancedRxFifoIntAll(uint8 u8CtrlId, boolean enable);
    static uint8 FlexCAN_GetEnhancedRxFIFOIntStatusFlag(uint8 u8CtrlId, uint8 IntStatusFlag);
    static inline uint8 FlexCAN_GetEnhancedRxFIFOIntEnableStatusFlag(uint8 u8CtrlId, uint8 intFlag);
    static void FlexCAN_ReadEnhancedRxFifo(uint8 u8CtrlId, Flexcan_Ip_MsgBuffType *rxFifo);
    static uint8 FlexCAN_ComputePayloadSize(uint8 dlcValue);
    #if (CAN_RXPOLL_SUPPORTED == STD_ON)
    static Flexcan_Ip_StatusType FlexCAN_RX_EnhanceFifo_Data_Read_Polling(uint8 u8CtrlId);
    #endif
    #if (FLEXCAN_DMA_ENABLE == STD_ON)
    static void Flexcan_Dma_Recv_Ready(uint8 u8CtrlId);
    static void Flexcan_Dma_Transfer_Stop(uint8 u8CtrlId);
    static inline void FlexCAN_SetEnhancedRxFifoDMAInt(uint8 u8CtrlId, boolean enable);
    #endif
#endif
#if (FLEXCAN_HR_TIMER == STD_ON)
static inline boolean FLEXCAN_IsHRTimeStampEnabled(uint8 u8CtrlId);
#endif
static void Can_FlexCan_InitTransmitMBs(uint8 Controller, uint8 u8HwOffset);

static void Can_FlexCan_InitReceiveMBs(uint8 Controller, uint8 u8HwOffset);

#if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
static void Can_FlexCan_InitRxGlobalMask(uint16 u16MBGlobalIndex, uint8 u8HwOffset, uint8 u8RxglobalMskFlag);
#endif
static void Can_FlexCan_InitRxInvidualMask(uint16 u16MBGlobalIndex, uint8 u8HwOffset);
static Std_ReturnType Can_FlexCan_SetControllerToStopMode(uint8 Controller,
const Can_ControlerDescriptorType* pCanControlerDescriptor, boolean canif_notification_required);
static Std_ReturnType Can_FlexCan_SetControllerToStartMode(uint8 Controller, const Can_ControlerDescriptorType* pCanControlerDescriptor);
static Std_ReturnType Can_FlexCan_SetControllerToSleepMode(uint8 Controller);
/* need to enclose this function for specific usage case: no HTHs configured */
#if ((CAN_TX_RX_INTR_SUPPORTED == STD_ON) || (CAN_TXPOLL_SUPPORTED == STD_ON))
static void Can_FlexCan_ProcessTxPoll(const uint8 controller,const uint16 u16MBGlobalIndex,const uint32 u32TempFlag,const uint8 u8IflagRegIndex);
#endif

#if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
static void Can_FlexCan_ProcessRxFifo(const uint8 controller,const uint8 u8MbIndex,const uint32  u32TempFlag);
#endif

static void Can_FlexCan_ProcessRxNormal(const uint8 controller,const uint16 u16MBGlobalIndex,const uint32 u32TempFlag,const uint8 u8IflagRegIndex);
static Flexcan_Ip_StatusType Can_FlexCan_UpdateMB(uint8 u8CtrlId, uint16 u16MBGlobalIndex, const Can_PduType* PduInfo, boolean bEnabledFD);
#if (CAN_DEV_ERROR_DETECT == STD_ON)
static Std_ReturnType Can_FlexCan_ValidHth(
                                            const Can_PduType * PduInfo,
                                            uint16 u16MBGlobalIndex,
                                            boolean bEnabledFD
                                        );
#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */

#ifdef CAN_FLEXCAN_CLKSRC_AVAILABLE
static Std_ReturnType Can_FlexCan_SellectClockSource( uint8 u8Controller, uint8 u8HwOffset, uint8 u8BaudrateIndex );
#endif /* CAN_FLEXCAN_CLKSRC_AVAILABLE */
static Std_ReturnType Can_FlexCan_GotoFreezeMode(uint8 u8HwOffset);
#if (FLEXCAN_DMA_ENABLE == STD_ON)
static Flexcan_Ip_StatusType Can_FlexCan_ExitFreezeMode(uint8 u8HwOffset);
#endif
static Std_ReturnType Can_FlexCan_ResetController( uint8 u8HwOffset);

static void Can_FlexCan_Init_Baudrate
(
    const uint8 u8HwOffset,
    const uint8 ControllerId,
    const uint8 u8BaudrateIndex
);

#if (CAN_FD_MODE_ENABLE == STD_ON)
boolean Can_Flexcan_FD_IsEnable(uint8 u8CtrlId);
#ifdef ERR_IPV_FLEXCAN_0016
    #if (ERR_IPV_FLEXCAN_0016 == STD_ON)
        static void Can_FlexCan_SetFDENBitErrata( uint8 u8HwOffset );
    #else
        #error : the define ERR_IPV_FLEXCAN_0016 must not be STD_OFF
    #endif /* (ERR_IPV_FLEXCAN_0016 == STD_ON) */
#endif /* (ERR_IPV_FLEXCAN_0016) */
#endif /* (CAN_FD_MODE_ENABLE == STD_ON) */

/*================================================================================================
*                                       LOCAL FUNCTIONS
=================================================================================================*/
/*================================================================================================*/
/**
* @brief          CAN Clock Enable and reset of CAN controller.
*
* @param[in]      Based on configuration order list (CanControllerId).
*
*
*/
void CAN_FlexCan_CLK_Enable(void)
{
#ifdef CAN_FCA_INDEX

        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_2_ADDR32(),(SW_RST_2_CAN2_TMR_SW_RST_MASK_U32 | SW_RST_2_CAN2_CORE_SW_RST_MASK_U32));
        REG_BIT_CLEAR32(WRAP_CK_RST_CAN_SOFT_RESET_ADDR32(), CAN_SOFT_RESET_SAFE_CAN2_SOFT_RESET_MASK_U32);
        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_1_ADDR32(),(SW_RST_1_CAN2_SW_PRST_MASK_U32));

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_ADDR32(),(CLK_M_EB_0_SAFE_CAN_PE_EB_MASK_U32));

        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_1_ADDR32(),(CLK_G_EB_1_TIME_STAMP_CLK_SAFE_CAN2_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_CAN2_CORE_EB_MASK_U32 \
                                                            | CLK_G_EB_1_PCLK_SAFE_CAN2_EB_MASK_U32));
#endif

#ifdef CAN_FCB_INDEX
        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_1_ADDR32(),(SW_RST_1_CAN3_SW_PRST_MASK_U32));

        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_2_ADDR32(),(SW_RST_2_CAN3_TMR_SW_RST_MASK_U32 | SW_RST_2_CAN3_CORE_SW_RST_MASK_U32));

        REG_BIT_CLEAR32(WRAP_CK_RST_CAN_SOFT_RESET_ADDR32(), CAN_SOFT_RESET_SAFE_CAN3_SOFT_RESET_MASK_U32);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_ADDR32(),(CLK_M_EB_0_SAFE_CAN_PE_EB_MASK_U32));

        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_1_ADDR32(),(CLK_G_EB_1_TIME_STAMP_CLK_SAFE_CAN3_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_CAN3_CORE_EB_MASK_U32 \
                                                        | CLK_G_EB_1_PCLK_SAFE_CAN3_EB_MASK_U32));
#endif

#ifdef CAN_FCC_INDEX

        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_2_ADDR32(),(SW_RST_2_CAN4_TMR_SW_RST_MASK_U32 | SW_RST_2_CAN4_CORE_SW_RST_MASK_U32 | SW_RST_2_CAN4_SW_PRST_MASK_U32));

        REG_BIT_CLEAR32(WRAP_CK_RST_CAN_SOFT_RESET_ADDR32(), CAN_SOFT_RESET_SAFE_CAN4_SOFT_RESET_MASK_U32);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_ADDR32(),(CLK_M_EB_0_SAFE_CAN_PE_EB_MASK_U32));
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_1_ADDR32(),(CLK_G_EB_1_CLK_SAFE_CAN4_CORE_EB_MASK_U32 | CLK_G_EB_1_PCLK_SAFE_CAN4_EB_MASK_U32));
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_ADDR32(),(CLK_G_EB_2_TIME_STAMP_CLK_SAFE_CAN4_EB_MASK_U32));


#endif

#ifdef CAN_FCD_INDEX

        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_2_ADDR32(),(SW_RST_2_CAN5_TMR_SW_RST_MASK_U32 | SW_RST_2_CAN5_CORE_SW_RST_MASK_U32 | SW_RST_2_CAN5_SW_PRST_MASK_U32));

        REG_BIT_CLEAR32(WRAP_CK_RST_CAN_SOFT_RESET_ADDR32(), CAN_SOFT_RESET_SAFE_CAN5_SOFT_RESET_MASK_U32);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_ADDR32(),(CLK_M_EB_0_SAFE_CAN_PE_EB_MASK_U32));

        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_1_ADDR32(),(CLK_G_EB_1_CLK_SAFE_CAN5_CORE_EB_MASK_U32 | CLK_G_EB_1_PCLK_SAFE_CAN5_EB_MASK_U32));
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_ADDR32(),(CLK_G_EB_2_TIME_STAMP_CLK_SAFE_CAN5_EB_MASK_U32));



#endif

#ifdef CAN_FCE_INDEX

        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_2_ADDR32(),(SW_RST_2_CAN6_TMR_SW_RST_MASK_U32 | SW_RST_2_CAN6_CORE_SW_RST_MASK_U32 | SW_RST_2_CAN6_SW_PRST_MASK_U32));

        REG_BIT_CLEAR32(WRAP_CK_RST_CAN_SOFT_RESET_ADDR32(), CAN_SOFT_RESET_SAFE_CAN6_SOFT_RESET_MASK_U32);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_ADDR32(),(CLK_M_EB_0_SAFE_CAN_PE_EB_MASK_U32));

        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_1_ADDR32(),(CLK_G_EB_1_CLK_SAFE_CAN6_CORE_EB_MASK_U32 | CLK_G_EB_1_PCLK_SAFE_CAN6_EB_MASK_U32));
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_ADDR32(),(CLK_G_EB_2_TIME_STAMP_CLK_SAFE_CAN6_EB_MASK_U32));
#endif

}

void Can_FlexCan_DisableInterrupts (uint8 u8Controller)
{
    uint8 u8RegCount=0U;
    uint8 u8HwOffset=0U;
    #if(CAN_ENHANCE_FIFO_ENABLE == STD_ON)
    Can_PtrControlerDescriptorType pCanControlerDescriptor = NULL_PTR;
    pCanControlerDescriptor = &(Can_pCurrentConfig->ControlerDescriptors[u8Controller]);
    #endif
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8Controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif

    do
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_WRITE32( Can_IflagImask[u8RegCount][u8HwOffset].u32CanImask, (uint32)(0U)); // PRQA S 2843
        u8RegCount++;
    }
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    while(u8RegCount < (CanStatic_pControlerDescriptors[u8Controller].u8NumberOfMB >> FLEXCAN_MB_SHIFT5BIT_U8));
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_07();
    /* Disable BusOff, Error, TxW, RxW interrupts. */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    REG_BIT_CLEAR32( FLEXCAN_CTRL(u8HwOffset), FLEXCAN_CTRL_BOFFMSK_U32);  // PRQA S 2842

    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */

    REG_BIT_CLEAR32( FLEXCAN_CTRL(u8HwOffset), FLEXCAN_CTRL_ERRMSK_U32); // PRQA S 2842

#if (CAN_FD_MODE_ENABLE == STD_ON)
    if ((((uint32)1U << u8HwOffset) & CAN_FD_CONTROLLER_SUPPORTED) != 0U)
    {
        /* Disable FAST error interrupt */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        REG_BIT_CLEAR32( FLEXCAN_CTRL2(u8HwOffset), FLEXCAN_FD_CTRL2_ERRMSK_FAST_U32);
    }
#endif
    #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
    if( CAN_CONTROLLERCONFIG_ERFIFO_U32 == (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_ERFIFO_U32))
    {
        if(enhanceFifoData[u8Controller].MBhandle.isPolling == (boolean)FALSE)
        {
            FlexCAN_SetEnhancedRxFifoIntAll(u8Controller,FALSE);
            enhanceFifoData[u8Controller].MBhandle.state = FLEXCAN_MB_IDLE;
        }
    }
    #endif
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_07();
}

void Can_FlexCan_EnableInterrupts ( uint8 u8Controller,
                                    const Can_ControlerDescriptorType* pCanControlerDescriptor)
{
    uint8 u8RegCount=0U;
    uint8 u8HwOffset=0U;
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8Controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
        /* Enable INTs from MBs. */
        do
        {
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32(Can_IflagImask[u8RegCount][u8HwOffset].u32CanImask, Can_ControllerStatuses[u8Controller].u32MBInterruptMask[u8RegCount]);// PRQA S 2843
            u8RegCount++;
        }

        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        while(u8RegCount < (CanStatic_pControlerDescriptors[u8Controller].u8NumberOfMB >> FLEXCAN_MB_SHIFT5BIT_U8));
        /* Mark flag that tells if at least one INT is enabled. */

    /*
    (CAN204) The Can module shall track all individual enabling and disabling of interrupts in other functions (i.e. Can_SetControllerMode), so that the correct interrupt enable state can be restored.
    */
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_08();
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if ( CAN_CONTROLLERCONFIG_BOPOL_EN_U32 != (CAN_CONTROLLERCONFIG_BOPOL_EN_U32 & CanStatic_pControlerDescriptors[u8Controller].u32Options))
    {
        /* BusOff - enable the interrupt. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_SET32( FLEXCAN_CTRL(u8HwOffset), FLEXCAN_CTRL_BOFFMSK_U32); // PRQA S 2842

        /* Mark flag that tells if at least one INT is enabled. */
    }

    if ( CAN_CONTROLLERCONFIG_ERR_EN_U32 == (CAN_CONTROLLERCONFIG_ERR_EN_U32 & (pCanControlerDescriptor->u32Options)))
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_SET32( FLEXCAN_CTRL(u8HwOffset), FLEXCAN_CTRL_ERRMSK_U32); // PRQA S 2842
    #if (CAN_FD_MODE_ENABLE == STD_ON)
        if ((((uint32)1U << u8HwOffset) & CAN_FD_CONTROLLER_SUPPORTED) != 0U)
        {
            /* Enable FAST error interrupt */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            REG_BIT_SET32( FLEXCAN_CTRL2(u8HwOffset), FLEXCAN_FD_CTRL2_ERRMSK_FAST_U32);
        }
    #endif
    }
    #if(CAN_ENHANCE_FIFO_ENABLE == STD_ON)
    if( CAN_CONTROLLERCONFIG_ERFIFO_U32 == (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_ERFIFO_U32))
    {
        #if (FLEXCAN_DMA_ENABLE == STD_ON)
        if((enhanceFifoData[u8Controller].MBhandle.isPolling == (boolean)FALSE) && \
            (enhanceFifoData[u8Controller].EnhanceFifoDmaEnable == (boolean)TRUE))
        {
            enhanceFifoData[u8Controller].MBhandle.state = FLEXCAN_MB_RX_BUSY;
            FlexCAN_SetEnhancedRxFifoDMAInt(u8Controller,TRUE);
        }
        #else
        if(enhanceFifoData[u8Controller].MBhandle.isPolling == (boolean)FALSE)
        {
            enhanceFifoData[u8Controller].MBhandle.state = FLEXCAN_MB_RX_BUSY;
            FlexCAN_SetEnhancedRxFifoIntAll(u8Controller,TRUE);
        }
        #endif
    }
    #endif
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_08();
}

/*================================================================================================*/
/**
* @brief          This function performs to set the FDEN bit in the CAN_MCR register for Can FD.
* @details        This function performs to set the FDEN for Can FD (Errata e10368).
*                 This routine is called by:
*                  - Can_ChangeBaudrate() from Can.c file.
*
* @param[in]      Controller hardware offset
*
* @pre            FlexCAN is already in freeze mode.
*
*
*/
#if (CAN_FD_MODE_ENABLE == STD_ON)
boolean Can_Flexcan_FD_IsEnable(uint8 u8CtrlId)
{
    Can_PtrControlerDescriptorType pCanControlerDescriptor = NULL_PTR;
    boolean bEnabledFD;
    uint8 u8BaudrateIndex;
     /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    pCanControlerDescriptor = &Can_pCurrentConfig->ControlerDescriptors[u8CtrlId];
    /* Get the index of the current baudrate */
    u8BaudrateIndex = Can_ControllerStatuses[u8CtrlId].u8CurrentBaudRateIndex;
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if (((boolean)TRUE == (pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_bFdEnable)))
    {
        bEnabledFD = (boolean)TRUE;
    }
    else
    {
        bEnabledFD = (boolean)FALSE;
    }
    return bEnabledFD;
}

#ifdef ERR_IPV_FLEXCAN_0016
    #if (ERR_IPV_FLEXCAN_0016 == STD_ON)
static void Can_FlexCan_SetFDENBitErrata( uint8 u8HwOffset )
{
#if STD_OFF == CAN_E10368_INCONSISTENT
    uint32          u32TotalElapsedTime = 0U;
#endif
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
#if STD_ON == CAN_E10368_INCONSISTENT
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), (uint32)(FLEXCAN_MCR_FDEN_U32));
#else

    #ifdef ERR_IPV_FLEXCAN_0016_ACTIVE
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        if (ERR_IPV_FLEXCAN_0016_ACTIVE == (boolean)TRUE)
    #endif /*ERR_IPV_FLEXCAN_0016_ACTIVE*/
        {
            /* Step 3: Set the LPB (Loop Back Mode) bit of the CAN_CTRL1 register. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_SET32( FLEXCAN_CTRL(u8HwOffset), (uint32)(FLEXCAN_CTRL_LPB_U32));

            /* Step 4: Configure only one message buffer to be transmitted.*/
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
            REG_WRITE32( FLEXCAN_MB_ID((u8HwOffset), (uint32)(0U)), (uint32)(0x682U) << (uint32)FLEXCAN_STANDARD_ID_SHIFT_U32);
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
            REG_WRITE32( FLEXCAN_MB((u8HwOffset), (uint32)(0U)), (uint32)(FLEXCAN_MBCS_CODETX_U32 | FLEXCAN_MBCS_CODETXEN_U32 | FLEXCAN_MBCS_SRR_U32| FLEXCAN_MBCS_RTR_U32 | ((uint32)0x5U << (uint32)16U)) );

            /*Extra steps, configure standard baudrate and fd baudrate */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32( FLEXCAN_CTRL(u8HwOffset), (uint32)((uint32)0x00490001U | FLEXCAN_CTRL_LPB_U32));
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32(FLEXCAN_FDCBT(u8HwOffset), (uint32)(0x00000421U));

            /* Step 5: Set the FDEN bit of the CAN_MCR register. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FDEN_U32);

            /* Step 6: Clear the HALT bit of the MCR register to leave freeze mode. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FRZ_U32);
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_HALT_U32);

            /* Step 7: Wait the FRZACK bit of the CAN_MCR register to be cleared by the hardware. */
            u32TotalElapsedTime = 0U;

            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            while ( (FLEXCAN_MCR_FRZACK_U32 == ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_FRZACK_U32)) && \
                    (u32TotalElapsedTime < Can_u32TicksDelayDuration))
            {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
            }

            /* Step 8: Wait the respective bit of the CAN_IFLAG register to be set (successfully transmission in loop back mode). */
            u32TotalElapsedTime = 0U;
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            while ( ( (uint32)0U == ((uint32)REG_READ32(FLEXCAN_IFLAG1(u8HwOffset))) ) && \
                    (u32TotalElapsedTime < Can_u32TicksDelayDuration))
            {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
            }

            /* Step 9: Clear the respective bit of the CAN_IFLAG register by writing 1. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32(  FLEXCAN_IFLAG1(u8HwOffset), (uint32)0xFFFFFFFFU);

            /* Step 10: Set the HALT and FRZ bits of the CAN_MCR register. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_HALT_U32);
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FRZ_U32);

            /* Step 11: Wait the FRZACK bit of the CAN_MCR register to be set by the hardware. */
            u32TotalElapsedTime = 0U;
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            while ( (FLEXCAN_MCR_FRZACK_U32 != ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_FRZACK_U32)) && \
                    (u32TotalElapsedTime < Can_u32TicksDelayDuration))
            {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
            }

            /*Extra steps, configure standard baudrate and fd baudrate */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32( FLEXCAN_CTRL(u8HwOffset), (uint32)0U );
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32(FLEXCAN_FDCBT(u8HwOffset), (uint32)0U);
            /* Step 12: Clear the LPB (Loop Back Mode) bit of the CAN_CTRL1 register. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_CLEAR32( FLEXCAN_CTRL(u8HwOffset), (uint32)(FLEXCAN_CTRL_LPB_U32));
        }
    #ifdef ERR_IPV_FLEXCAN_0016_ACTIVE
        else
        {
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), (uint32)(FLEXCAN_MCR_FDEN_U32));
        }
    #endif /*ERR_IPV_FLEXCAN_0016_ACTIVE*/
#endif /* Errata inconsistency */
}
    #endif /* (ERR_IPV_FLEXCAN_0016 == STD_ON) */
#endif /* (ERR_IPV_FLEXCAN_0016) */
#endif /* (CAN_FD_MODE_ENABLE == STD_ON) */
/*================================================================================================*/
/**
* @brief          Service for Rx FIFO initialization in the Can_FlexCan_InitController function
* @details        Service for Rx FIFO initialization in the Can_FlexCan_InitController function
*
*                 This routine is called by:
*                  - Can_FlexCan_InitController()
*
* @param[in]      + Controller: CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
*                 + u8HwOffset: The hardware offset for this controller.
*
*/
#if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
static void Can_FlexCan_InitRxFiFo( uint8 Controller, uint8 u8HwOffset)
{
    /* Local copy of pointer to the controller descriptor. */
    Can_PtrControlerDescriptorType pCanControlerDescriptor = NULL_PTR;
    /* Controller hardware offset on chip. */
    /* Used to save the the index pointing to the table id connfiguration. */
    uint16             u16RxFifoTableIdIndex = 0U;
    /* Used to index the Table ID for RxFifo. */
    uint8             u8RxFifoTableId = 0U;
    /* Used to access configured table id and filtermask. */
    uint16             u16TempIndex = 0U;
    /* Used to filter FIFO number */
    uint8             u8FilterIndex = 0U;
    /* Index of MB */
    uint16             u16MbGlobalIndex = 0U;
    /* Fill the local pointer copy with address of the Controller Descriptor.  */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    pCanControlerDescriptor = &(Can_pCurrentConfig->ControlerDescriptors[Controller]);

    /* If RX FIFO is used, then configure the Controller's registers for Rx Fifo. */
    if ( CAN_CONTROLLERCONFIG_RXFIFO_U32 == (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_RXFIFO_U32) )
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_SET32(FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FEN_U32) ;

        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_RMW32( FLEXCAN_CTRL2(u8HwOffset),(FLEXCAN_CTRL2_RFFN_U32) ,(uint32)((((uint32)Can_pCurrentConfig->ControlerDescriptors[Controller].u8RxFiFoUsedMb-(uint32)8U)/(uint32)2U)<<24U));
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_WRITE32(FLEXCAN_RXFGMASK(u8HwOffset), (((uint32)(Can_pCurrentConfig->ControlerDescriptors[Controller].u32RxFifoGlobalMask)) & FLEXCAN_RXFGMASK_CONFIG_MASK_U32));
        /* Processing MB must start after the last MB used by the Rx Fifo filters */
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_11();
        switch (pCanControlerDescriptor-> Can_eLegacyAcceptanceMode)
        {
            case CAN_LEGACY_FIFO_FORMAT_A:
                /* One full ID per filter element - clear IDAM bits. */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_RMW32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_IDAM_U32, ((uint32)(FLEXCAN_MCR_IDAM32_U32))) ;
                break;

            case CAN_LEGACY_FIFO_FORMAT_B:
                /* Two full standard IDs or two partial 14-bit exteneded IDs per filter element. */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_RMW32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_IDAM_U32, ((uint32)(FLEXCAN_MCR_IDAM16_U32))) ;
                break;

            case CAN_LEGACY_FIFO_FORMAT_C:
                /* Four partial 8-bit IDs (standard or extended) per filter element. */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_RMW32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_IDAM_U32, ((uint32)(FLEXCAN_MCR_IDAM08_U32))) ;
                break;

            case CAN_LEGACY_FIFO_FORMAT_D:
                /* RX Fifo is enabled, but all frames will be rejected. */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_RMW32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_IDAM_U32, ((uint32)(FLEXCAN_MCR_IDAM_U32))) ;
                break;
            default:
                /* Nothing to do. */
                break;
        } /* end switch. */
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_11();
        /*Initialize the index used to acces the fifo Rx fifo filter list for all controllers*/
        u16RxFifoTableIdIndex = 0U;
        /* Calculate the index pointing to table id configuration. */
        for(u16TempIndex = 0U; u16TempIndex < ((uint16)Controller); u16TempIndex++)
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if ( CAN_CONTROLLERCONFIG_RXFIFO_U32 == (Can_pCurrentConfig->ControlerDescriptors[u16TempIndex].u32Options & CAN_CONTROLLERCONFIG_RXFIFO_U32) )
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u16RxFifoTableIdIndex = u16RxFifoTableIdIndex + (4U*(((uint16)(Can_pCurrentConfig->ControlerDescriptors[u16TempIndex].u8RxFiFoUsedMb)) - 6U));
            }
        }
        u16MbGlobalIndex = Can_ControllerStatuses[Controller].u16MBMapping[0];
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u8FilterIndex = ((Can_pCurrentConfig->ControlerDescriptors[Controller].u8RxFiFoUsedMb - 8U) / 2U);
        /* Init the IDTable and RXIMR registers of RxFifo. */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        for ( u16TempIndex = u16RxFifoTableIdIndex; u16TempIndex < (u16RxFifoTableIdIndex + (4U * (((uint16)(Can_pCurrentConfig->ControlerDescriptors[Controller].u8RxFiFoUsedMb)) - 6U))); u16TempIndex++)
        {
            /* Calculate the physical address for each table to write the Table ID and FilterMask. */
            REG_WRITE32( FLEXCAN_RXFIFO_ID((u8HwOffset), (uint32)(u8RxFifoTableId)),
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            (uint32)(((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MbGlobalIndex]).Can_pHwFilterConfig[u16TempIndex].u32TableId)));

        #if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
            /* Check if BCC support is enabled in configuration */
            if ( CAN_CONTROLLERCONFIG_BCC_EN_U32 != (CanStatic_pControlerDescriptors[Controller].u32Options & CAN_CONTROLLERCONFIG_BCC_EN_U32) )
            {
        #endif
            if (u8RxFifoTableId <= Can_Flexcan_aNumFilter[u8FilterIndex])
            {
            REG_WRITE32(FLEXCAN_RXIMR((u8HwOffset), (uint32)(u8RxFifoTableId)),
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            (uint32)(((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MbGlobalIndex]).Can_pHwFilterConfig[u16TempIndex].u32TableFilterMask)));
            }
        #if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
            }
        #endif //(CAN_BCC_SUPPORT_ENABLE == STD_ON)
            /* Increment the Table Id index for RxFifo configuration. */
            u8RxFifoTableId++;
        }

        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if ((boolean)TRUE != Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MbGlobalIndex].CanHwObjectUsesPolling)
        {
            /* Check if Overflow RxFifo interrupt is enabled and set the IMASK bit if yes. */
            if ( CAN_CONTROLLERCONFIG_OVER_EN_U32 == (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_OVER_EN_U32) )
            {
                Can_ControllerStatuses[Controller].u32MBInterruptMask[FLEXCAN_IMASK1_INDEX_U8] |= FLEXCAN_FIFO_OVERFLOW_INT_MASK_U32;
                Can_ControllerStatuses[Controller].u32MBInterruptRxMask[FLEXCAN_IMASK1_INDEX_U8] |= FLEXCAN_FIFO_OVERFLOW_INT_MASK_U32;
            }
            /* Check if Warning RxFifo interrupt is enabled and set the IMASK bit if yes. */
            if ( CAN_CONTROLLERCONFIG_WARN_EN_U32 == (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_WARN_EN_U32) )
            {
                Can_ControllerStatuses[Controller].u32MBInterruptMask[FLEXCAN_IMASK1_INDEX_U8] |= FLEXCAN_FIFO_WARNING_INT_MASK_U32;
                Can_ControllerStatuses[Controller].u32MBInterruptRxMask[FLEXCAN_IMASK1_INDEX_U8] |= FLEXCAN_FIFO_WARNING_INT_MASK_U32;
            }
            /* If RxFifo is enabled, then frames are implicitly enabled. IDAM bits can filter the messages or can block at all. */
            Can_ControllerStatuses[Controller].u32MBInterruptMask[FLEXCAN_IMASK1_INDEX_U8] |= FLEXCAN_FIFO_AVAILABLE_INT_MASK_U32;
            Can_ControllerStatuses[Controller].u32MBInterruptRxMask[FLEXCAN_IMASK1_INDEX_U8] |= FLEXCAN_FIFO_AVAILABLE_INT_MASK_U32;
        }
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        Can_ControllerStatuses[Controller].u8FirstTxMBIndex = Can_pCurrentConfig->ControlerDescriptors[Controller].u8RxFiFoUsedMb;
    }
}
#endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */

#if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
/*================================================================================================*/
/**
* @brief          Initialize Filter Global Mask for Receive Message buffer
* @details        Initialize Filter Global Mask for Receive Message buffer
*
*                 This routine is called by:
*                  - Can_FlexCan_InitReceiveMBs()
*
* @param[in]      + u16MBGlobalIndex: Index of MB in the MBs' information structure to process.
*                 + u8HwOffset: The hardware offset for this controller.
*
*/

static void Can_FlexCan_InitRxGlobalMask( uint16 u16MBGlobalIndex, uint8 u8HwOffset, uint8 u8RxglobalMskFlag)
{
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType  pCanMbConfigContainer = NULL_PTR;
    /* Variable for indexing the MBs inside a single controller. */
    uint8             u8MbCtrlIndex = 0U;

    /* Pointer to the MB container structure. */
    pCanMbConfigContainer   = &(Can_pCurrentConfig->MBConfigContainer);
    /* Get the index of Hardware Message Buffer */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
    u8MbCtrlIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;
    /* Check if BCC support is enabled in configuration */
#if (CAN_EXTENDEDID == STD_ON)
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if ( CAN_STANDARD == (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdType) )
    {
#endif /* (CAN_EXTENDEDID == STD_ON) */

        if((u8MbCtrlIndex != FLEXCAN_MB_14_U8) && (u8MbCtrlIndex != FLEXCAN_MB_15_U8) && (u8RxglobalMskFlag == 0U))
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if(CAN_MAXMASKCOUNT !=(((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex))
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_RXMGMASK(u8HwOffset), (((uint32)((uint32)(Can_pCurrentConfig->pFilterMasks)[((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex] << 18U)) & FLEXCAN_RXMGMASK_CONFIG_MASK_U32));
            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_RXMGMASK(u8HwOffset), (uint32)(FLEXCAN_NO_MASK_U32));
            }

        }
        else if(u8MbCtrlIndex == FLEXCAN_MB_14_U8)
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if(CAN_MAXMASKCOUNT !=(((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex))
            {
                 /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                 /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                 /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_RX14MASK(u8HwOffset), (((uint32)((uint32)(Can_pCurrentConfig->pFilterMasks)[((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex] << 18U)) & FLEXCAN_RX14MASK_CONFIG_MASK_U32));

            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_RX14MASK(u8HwOffset), ((FLEXCAN_NO_MASK_U32) & FLEXCAN_RX14MASK_CONFIG_MASK_U32));

            }
        }
        else if(u8MbCtrlIndex == FLEXCAN_MB_15_U8)
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if(CAN_MAXMASKCOUNT !=(((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex))
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_RX15MASK(u8HwOffset), (((uint32)((uint32)(Can_pCurrentConfig->pFilterMasks)[((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex] << 18U)) & FLEXCAN_RX15MASK_CONFIG_MASK_U32));
            }
            else
            {
                 /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                 /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                 /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_RX15MASK(u8HwOffset), ((FLEXCAN_NO_MASK_U32) & FLEXCAN_RX15MASK_CONFIG_MASK_U32));

            }
        }
        else
        {
            /* Already the  RX Global MASK register is updated, its used as acceptance mask for all Rx MBs except for 14 and 15 MB's*/
        }
#if (CAN_EXTENDEDID == STD_ON)
    }
    else
    {
        if((u8MbCtrlIndex != FLEXCAN_MB_14_U8) && (u8MbCtrlIndex != FLEXCAN_MB_15_U8) && (u8RxglobalMskFlag == 0U))
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if(CAN_MAXMASKCOUNT !=(((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex))
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_RXMGMASK(u8HwOffset), (((uint32)((Can_pCurrentConfig->pFilterMasks)[((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex])) & FLEXCAN_RXMGMASK_CONFIG_MASK_U32));
            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_RXMGMASK(u8HwOffset), (uint32)(FLEXCAN_NO_MASK_U32));
            }
        }
        else if(u8MbCtrlIndex == FLEXCAN_MB_14_U8)
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if(CAN_MAXMASKCOUNT !=(((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex))
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_RX14MASK(u8HwOffset), (((uint32)((Can_pCurrentConfig->pFilterMasks)[((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex])) & FLEXCAN_RX14MASK_CONFIG_MASK_U32));

            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_RX14MASK(u8HwOffset), ((FLEXCAN_NO_MASK_U32) & FLEXCAN_RX14MASK_CONFIG_MASK_U32));

            }
        }
        else if(u8MbCtrlIndex == FLEXCAN_MB_15_U8)
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if(CAN_MAXMASKCOUNT !=(((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex))
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_RX15MASK(u8HwOffset), (((uint32)((Can_pCurrentConfig->pFilterMasks)[((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex])) & FLEXCAN_RX15MASK_CONFIG_MASK_U32));

            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_RX15MASK(u8HwOffset), ((FLEXCAN_NO_MASK_U32) & FLEXCAN_RX15MASK_CONFIG_MASK_U32));

            }
        }
        else
        {
            /* Already the  RX Global MASK register is updated, its used as acceptance mask for all Rx MBs except for 14 and 15 MB's*/
        }
    }
#endif /* (CAN_EXTENDEDID == STD_ON) */
}
#endif /* CAN_BCC_SUPPORT_ENABLE == STD_ON */

/*================================================================================================*/
/**
* @brief          Initialize Filter Individual Mask for Receive Message buffer
* @details        Initialize Filter Individual Mask for Receive Message buffer
*
*                 This routine is called by:
*                  - Can_FlexCan_InitReceiveMBs()
*
* @param[in]      + u16MBGlobalIndex: Index of MB in the MBs' information structure to process.
*                 + u8HwOffset: The hardware offset for this controller.
*
*/
static void Can_FlexCan_InitRxInvidualMask( uint16 u16MBGlobalIndex, uint8 u8HwOffset)
{
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType  pCanMbConfigContainer = NULL_PTR;
    /* Variable for indexing the MBs inside a single controller. */
    uint8             u8MbCtrlIndex = 0U;

    /* Pointer to the MB container structure. */
    pCanMbConfigContainer   = &(Can_pCurrentConfig->MBConfigContainer);
    /* Get the index of Hardware Message Buffer */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
    u8MbCtrlIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;

    #if (CAN_EXTENDEDID == STD_ON)
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if ( CAN_STANDARD == (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdType) )
        {
    #endif /* (CAN_EXTENDEDID == STD_ON) */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
            if(CAN_MAXMASKCOUNT !=(((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex))
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /*COMPILE ERROR*/
                // REG_WRITE32(FLEXCAN_RXIMR((u8HwOffset), (uint32)(u8MbCtrlIndex)), (uint32)((uint32)(Can_pCurrentConfig->pFilterMasks)[((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex] << 18U));

                REG_WRITE32(FLEXCAN_RXIMR((u8HwOffset), (uint32)(u8MbCtrlIndex)),
                 /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                 /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                 /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                (uint32)(((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex]).Can_pHwFilterConfig->u32TableFilterMask)));
            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_RXIMR((u8HwOffset), (uint32)(u8MbCtrlIndex)), (uint32)(FLEXCAN_NO_MASK_U32));

            }
    #if (CAN_EXTENDEDID == STD_ON)
        }
        else
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
            if(CAN_MAXMASKCOUNT !=(((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex))
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                // REG_WRITE32(FLEXCAN_RXIMR((u8HwOffset), (uint32)(u8MbCtrlIndex)), (uint32)((Can_pCurrentConfig->pFilterMasks)[((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdMaskIndex]));
                REG_WRITE32(FLEXCAN_RXIMR((u8HwOffset), (uint32)(u8MbCtrlIndex)),
                 /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                 /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                 /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                (uint32)(((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex]).Can_pHwFilterConfig->u32TableFilterMask)));
            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_RXIMR((u8HwOffset), (uint32)(u8MbCtrlIndex)), (uint32)(FLEXCAN_NO_MASK_U32));

            }
        }
    #endif /* (CAN_EXTENDEDID == STD_ON) */
}

/*================================================================================================*/
/**
* @brief          Service for Receive Message buffer initialization in the Can_FlexCan_InitController function
* @details        Service for Receive Message buffer initialization in the Can_FlexCan_InitController function
*
*                 This routine is called by:
*                  - Can_FlexCan_InitController()
*
* @param[in]      + Controller: CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
*                 + u8HwOffset: The hardware offset for this controller.
*
*/
static void Can_FlexCan_InitReceiveMBs( uint8 Controller, uint8 u8HwOffset )
{
#if ((CAN_LEGACY_FIFO_ENABLE == STD_ON) || (CAN_ENHANCE_FIFO_ENABLE == STD_ON) || (CAN_BCC_SUPPORT_ENABLE == STD_ON))
    /* Local copy of pointer to the controller descriptor. */
    Can_PtrControlerDescriptorType pCanControlerDescriptor = NULL_PTR;
#endif/* ((CAN_LEGACY_FIFO_ENABLE == STD_ON) || (CAN_BCC_SUPPORT_ENABLE == STD_ON)) */
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType  pCanMbConfigContainer = NULL_PTR;
    /* Variable for indexing all the MBs fron hardware unit chain (all controllers). */
    uint16            u16MBGlobalIndex = 0U;
    /* ID of current MB. */
    uint32            u32MbMessageId = 0U;
    /* Temporary register value. */
    uint32            u32MbConfig = 0U;
    /* Variable for indexing the MBs inside a single controller. */
    uint8             u8MbCtrlIndex = 0U;
#if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
    /* The Flag prevent to set value to Global Mask many time */
    uint8 u8RxglobalMskFlag = 0U;
#endif

#if ((CAN_LEGACY_FIFO_ENABLE == STD_ON) ||(CAN_ENHANCE_FIFO_ENABLE == STD_ON))
    /* Fill the local pointer copy with address of the Controller Descriptor.  */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    pCanControlerDescriptor = &(Can_pCurrentConfig->ControlerDescriptors[Controller]);
#endif /* ((CAN_LEGACY_FIFO_ENABLE == STD_ON) || (CAN_BCC_SUPPORT_ENABLE == STD_ON)) */

    pCanMbConfigContainer   = &(Can_pCurrentConfig->MBConfigContainer);

    /* Parse all MBs that are of type RECEIVE from the chain list, but process only the MBs for controller transmitted as parameter in this function. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    for (u16MBGlobalIndex = 0U; u16MBGlobalIndex < (uint16)Can_pCurrentConfig->uCanFirstHTHIndex; u16MBGlobalIndex++)
    {
        /* u16MBGlobalIndex variable is incrementing based of existing HOH for MBs. */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        if ( Controller == (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8ControllerId))
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
            u8MbCtrlIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;
        #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON) /*skip enhance fifo MB config*/
            if ( (CAN_CONTROLLERCONFIG_ERFIFO_U32 != (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_ERFIFO_U32)))
            {
        #elif (CAN_LEGACY_FIFO_ENABLE == STD_ON)
            /* Skip the MB configuration if FIFO is enabled and this is the FIRST RX MB configured . */
            if ( (CAN_CONTROLLERCONFIG_RXFIFO_U32 != (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_RXFIFO_U32)) ||
                 (u8MbCtrlIndex != (uint8)0U)
               )
            {
        #else
        #endif /* CAN_LEGACY_FIFO_ENABLE == STD_ON  */
            #if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
                /* Check if BCC support is enabled in configuration */
                if ( CAN_CONTROLLERCONFIG_BCC_EN_U32 == (CanStatic_pControlerDescriptors[Controller].u32Options & CAN_CONTROLLERCONFIG_BCC_EN_U32) )
                {
                    Can_FlexCan_InitRxGlobalMask( u16MBGlobalIndex, u8HwOffset, u8RxglobalMskFlag);
                    u8RxglobalMskFlag++;
                }
                else
                {
            #endif /* CAN_BCC_SUPPORT_ENABLE == STD_ON */

                    Can_FlexCan_InitRxInvidualMask( u16MBGlobalIndex, u8HwOffset);

            #if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
                }
            #endif /* CAN_BCC_SUPPORT_ENABLE == STD_ON */

                /* Get the ID of the current MB. */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u32MbMessageId = (uint32)((pCanMbConfigContainer->pMessageBufferConfigsPtr + u16MBGlobalIndex)->uMessageId);

                /* Clear variable for every MB. */
                u32MbConfig = (uint32)0U;

            #if (CAN_EXTENDEDID == STD_ON)
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                if ( CAN_STANDARD == (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->uIdType) )
                {
            #endif /* (CAN_EXTENDEDID == STD_ON) */
                    /* Copy the Message ID (serves as acceptance filter for Rx MBs). For Standard type, ID is placed on bits 28:18 on ID Reg of the MB structure. */
                    u32MbMessageId <<= FLEXCAN_STANDARD_ID_SHIFT_U32;
            #if (CAN_EXTENDEDID == STD_ON)
                }
                else
                {
                    /* Set the IDE bit if the ID type is EXTENDED or MIXED. */
                    u32MbConfig = FLEXCAN_MBCS_IDE_U32 ;
                   /* For EXTENDED MB type the ID is placed starting from bits 0 ( unlike STANDARD type when is placed starting to bit 18). */
                }
            #endif /* (CAN_EXTENDEDID == STD_ON) */

                /* Enable the MB as a Rx object. MB is used for Rx & Mark the buffer as empty. */
                u32MbConfig |= (FLEXCAN_MBCS_CODERXEMPTY_U32);

                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex)), (uint32)(u32MbConfig));
                /* Copy the Message ID (serves as acceptance filter for Rx MBs). */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_MB_ID((u8HwOffset), (uint32)(u16MBGlobalIndex)), (uint32)((u32MbMessageId) | ((REG_READ32(FLEXCAN_MB_ID((u8HwOffset), (uint32)(u16MBGlobalIndex)))) & 0xE0000000U)));

                /* Save the mask bit from IMASK register for this MB used by Can_EnableControllerInterrupts() API. */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                if ((boolean)TRUE != pCanMbConfigContainer->pMessageBufferConfigsPtr[u16MBGlobalIndex].CanHwObjectUsesPolling)
                {
                    Can_ControllerStatuses[Controller].u32MBInterruptMask[(uint8)((uint8)u8MbCtrlIndex >> FLEXCAN_MB_SHIFT5BIT_U8)] |= ((uint32)1U << (uint8)(u8MbCtrlIndex & FLEXCAN_MASK_32BITS_U32));
                    Can_ControllerStatuses[Controller].u32MBInterruptRxMask[(uint8)((uint8)u8MbCtrlIndex >> FLEXCAN_MB_SHIFT5BIT_U8)] |= ((uint32)1U << (uint8)(u8MbCtrlIndex & FLEXCAN_MASK_32BITS_U32));
                }
                if (Can_ControllerStatuses[Controller].u8FirstTxMBIndex < (uint8)(u8MbCtrlIndex + (uint8)1U))
                {
                    /* At this point "u8MbCtrlIndex" is updated and considering RxFifo if enebaled also. */
                    Can_ControllerStatuses[Controller].u8FirstTxMBIndex = u8MbCtrlIndex + 1U;
                }
            #if ((CAN_LEGACY_FIFO_ENABLE == STD_ON) ||  (CAN_ENHANCE_FIFO_ENABLE == STD_ON))
            }
            #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
        }
    }
}

/*================================================================================================*/
/**
* @brief          Service for Transmit Message buffer initialization in the Can_FlexCan_InitController function
* @details        Service for Transmit Message buffer initialization in the Can_FlexCan_InitController function
*
*                 This routine is called by:
*                  - Can_FlexCan_InitController()
*
* @param[in]      + Controller: CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
*                 + u8HwOffset: The hardware offset for this controller.
*
*/
static void Can_FlexCan_InitTransmitMBs( uint8 Controller, uint8 u8HwOffset )
{
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType  pCanMbConfigContainer = NULL_PTR;
    /* Variable for indexing all the MBs fron hardware unit chain (all controllers). */
    uint16            u16MBGlobalIndex = 0U;
    /* Variable for indexing the MBs inside a single controller. */
    uint8             u8MbCtrlIndex = 0U;

    /* Fill the local pointer copy with address of the Controller Descriptor.  */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    pCanMbConfigContainer   = &(Can_pCurrentConfig->MBConfigContainer);

    /* Parse all MBs that are of type TRANSMIT from the chain list, but process only the MBs for controller transmitted as parameter in this function. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    for (u16MBGlobalIndex = (uint16)Can_pCurrentConfig->uCanFirstHTHIndex; u16MBGlobalIndex < (uint16)pCanMbConfigContainer->uMessageBufferConfigCount; u16MBGlobalIndex++)
    {
        /* u16MBGlobalIndex variable is incrementing based of existing HOH for MBs. */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used  */
        if ( Controller == (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8ControllerId))
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4 */
            if (CAN_TRANSMIT == ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->eMBType )
            {
                    /* Enable the MB as an TX object. MB is used for Tx & SRR must be set for Tx buffers. */
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                    REG_WRITE32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex)), (uint32)(FLEXCAN_MBCS_CODETX_U32 | FLEXCAN_MBCS_SRR_U32));

                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    if ((boolean)TRUE != pCanMbConfigContainer->pMessageBufferConfigsPtr[u16MBGlobalIndex].CanHwObjectUsesPolling)
                    {
                        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                        u8MbCtrlIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;
                        Can_ControllerStatuses[Controller].u32MBInterruptMask[(uint8)((uint8)u8MbCtrlIndex >> FLEXCAN_MB_SHIFT5BIT_U8)] |= ((uint32)1U << (uint8)(u8MbCtrlIndex & FLEXCAN_MASK_32BITS_U32));
                        Can_ControllerStatuses[Controller].u32MBInterruptTxMask[(uint8)((uint8)u8MbCtrlIndex >> FLEXCAN_MB_SHIFT5BIT_U8)] |= ((uint32)1U << (uint8)(u8MbCtrlIndex & FLEXCAN_MASK_32BITS_U32));
                    }

            }
        }
    }

}

/*================================================================================================*/
/**
* @brief          Service to Perform software triggered state transitions of the CAN controller State machine.
* @details        Transition controller to Stop state/mode.
*
*                 This routine is called by:
*                  - Can_FlexCan_SetControllerMode()
*
* @param[in]      Controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      pCanControlerDescriptor Pointer to controller descriptor configuration
* @param[in]      Transition Possible transitions
*
* @return         Std_ReturnType
* @retval         E_OK transition initiated
* @retval         E_NOT_OK development or production error
*
*/
static Std_ReturnType Can_FlexCan_SetControllerToStopMode(  uint8 Controller,
                                                            const Can_ControlerDescriptorType* pCanControlerDescriptor,
                                                            boolean canif_notification_required)
{
    /* Variable for return status. */
    Std_ReturnType  eReturnValue = (Std_ReturnType)E_NOT_OK;
    uint16          u16MBGlobalIndex = 0U;
    /* Controller hardware offset on chip. */
    uint8           u8HwOffset = 0U;
    /* Temporary variable for MB config register. */
    uint32          u32MbConfig = 0U;
#if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
    /*Temporary variable verify Rx FIFO is enabled or no*/
    boolean bFifoMB = (boolean)FALSE;
#endif
    /* Timeout counter. */
    uint32          u32TotalElapsedTime = 0U;

    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[Controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eReturnValue;
    }
    #endif
    /*
    (PR-MCAL-3057) The Can driver shall not create a development error if the CanIf requests a transision to a state that was already reached.
    */
    if ( CAN_CS_STOPPED == Can_ControllerStatuses[Controller].ControllerState)
    {
        /* If the controller is already in STOP state, return E_OK. */
        eReturnValue = (Std_ReturnType)E_OK;
    }
    else
    {
        /* Transit Controller state STARTED to STOPPED*/
        if ( CAN_CS_STARTED == Can_ControllerStatuses[Controller].ControllerState)
        {
            /*
            * (CAN263) The function Can_SetControllerMode(CAN_CS_STOPPED) shall set the bits inside the CAN hardware such that the CAN controller
            * stops participating on the network.
            */
            if ((Std_ReturnType)E_OK == Can_FlexCan_GotoFreezeMode(u8HwOffset))
            {
            #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
                /* [SWS_CAN_00499] The CAN driver shall deactivate Pretended Networking before the CAN Controller is stopped by SetControllerMode(CAN_CS_STOPPED). */
                 /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                 /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(FLEXCAN_MCR(u8HwOffset), ((~FLEXCAN_PNET_ENABLE_U32) & REG_READ32 (FLEXCAN_MCR(u8HwOffset))));
                Can_ControllerStatuses[Controller].eCanIcomState = CAN_ICOM_DEACTIVATED;
            #endif

                /* Check if Software BusOff Recovery is enabled. */
                if ( CAN_CONTROLLERCONFIG_BUSOFFSWREC_U32 == (CanStatic_pControlerDescriptors[Controller].u32Options & CAN_CONTROLLERCONFIG_BUSOFFSWREC_U32) )
                {
                    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_06();
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    REG_BIT_CLEAR32( FLEXCAN_CTRL(u8HwOffset), FLEXCAN_CTRL_BOFFREC_U32);
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    REG_BIT_SET32( FLEXCAN_CTRL(u8HwOffset), FLEXCAN_CTRL_BOFFREC_U32);
                    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_06();
                }
                /*if Rx FIFO is enabled.*/
                #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                if(CAN_CONTROLLERCONFIG_RXFIFO_U32 == ((Can_pControlerDescriptors[Controller].u32Options) & CAN_CONTROLLERCONFIG_RXFIFO_U32))
                {
                    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_06();
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    /*Clear flags for FIFO before delete content of FIFO*/
                    REG_BIT_SET32( FLEXCAN_IFLAG1(u8HwOffset), (FLEXCAN_FIFO_OVERFLOW_INT_MASK_U32|FLEXCAN_FIFO_WARNING_INT_MASK_U32|FLEXCAN_FIFO_AVAILABLE_INT_MASK_U32));
                    /*When this bit was trigged, the FIFO content was cleared*/
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    REG_BIT_SET32( FLEXCAN_IFLAG1(u8HwOffset), FLEXCAN_IFLAG1_BUF0I_U32);
                    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_06();
                    bFifoMB = (boolean)TRUE;
                }
                #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
                /* Loop through all MBs. -> Cancel pending messages. */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                for ( u16MBGlobalIndex = 0U; u16MBGlobalIndex < Can_pCurrentConfig->MBConfigContainer.uMessageBufferConfigCount; u16MBGlobalIndex++)
                {
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                    if  ( Controller == (((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8ControllerId)
                        )
                    {
                    #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                        if ((boolean)FALSE == bFifoMB)
                        {
                    #endif
                            /*
                             * (CAN282) The function Can_SetControllerMode(CAN_CS_STOPPED) shall cancel pending messages.
                             *(CAN273)After bus-off detection, the Can module shall cancel still pending messages without raising a cancellation notification.
                             */
                            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                            u32MbConfig = ( ((uint32)REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex))) & ~FLEXCAN_MBCS_CODE_U32) | FLEXCAN_MBCS_CODETX_U32 );
                            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                            REG_WRITE32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex)), (uint32)(u32MbConfig));
                    #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                        }
                        else
                        {
                            bFifoMB = (boolean)FALSE;
                        }
                    #endif
                    }
                }
                /*
                 * The Can module shall track all individual enabling and disabling of  interrupts in other functions (i.e. Can_SetControllerMode), so that the correct interrupt enable state can be restored.
                 * When Freeze mode (or Autosar equiv Stop mode) need to not participate on network -> no interrupt is required to be enabled.
                 */
                /* Check if Ints are enabled by Can_EnableControllerInterrupts. */
                if ( CAN_INTERRUPT_ENABLED == Can_ControllerStatuses[Controller].eInterruptMode )
                {
                    Can_FlexCan_DisableInterrupts(Controller);
                }
                #if (FLEXCAN_DMA_ENABLE == STD_ON)
                if((CanStatic_pControlerDescriptors[Controller].CanEnhanceFifoUsesDMA) == TRUE)
                {
                    Flexcan_Dma_Transfer_Stop(Controller);
                }
                #endif
                /* Disable module */
                SchM_Enter_Can_CAN_EXCLUSIVE_AREA_06();
                REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MDIS_U32);
                SchM_Exit_Can_CAN_EXCLUSIVE_AREA_06();
                /* Load local time-out variable with configured time-out value*/
                u32TotalElapsedTime = 0U;
                /* After controller disable, wait until low power mode acknowledgement bit to set*/
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                while ( (FLEXCAN_MCR_LPMACK_U32 != ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_LPMACK_U32)) && \
                        (u32TotalElapsedTime < Can_u32TicksDelayDuration) \
                      )
                {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
                }
                /* Timeout is not reached -> Controller has entered to Disable Mode */
                if (u32TotalElapsedTime < Can_u32TicksDelayDuration)
                {
                    eReturnValue = (Std_ReturnType)E_OK;
                }
            }
        }
        else
        {
            /* Transit Controller state SLEEP to STOPPED*/
            if (CAN_CS_SLEEP == Can_ControllerStatuses[Controller].ControllerState)
            {
                /* When Wakeup is not supported the driver should do nothing and return E_OK. */
                eReturnValue = (Std_ReturnType)E_OK;
            }
#if (CAN_DEV_ERROR_DETECT == STD_ON)
            else
            {
                (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_SET_CONTROLLER_MODE, (uint8)CAN_E_TRANSITION);
            }
#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */
        }
    }
    /* @violates @ref Can_Flexcan_c_REF_8 Results boolean operations whose results are maybe variant */
    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        /* Set the Stop state to the controller. */
        Can_ControllerStatuses[Controller].ControllerState = CAN_CS_STOPPED;
        /*Do not notify CanIf for bus off events*/
        if((boolean)TRUE == canif_notification_required)
        {
            CanIf_ControllerModeIndication(Controller, CAN_CS_STOPPED);
        }
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief          Service to Perform software triggered state transitions of the CAN controller State machine.
* @details        Transition controller to Start state/mode.
*
*                 This routine is called by:
*                  - Can_FlexCan_SetControllerMode()
*
* @param[in]      Controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      pCanControlerDescriptor Pointer to controller descriptor configuration
*
* @return         Std_ReturnType
* @retval         E_OK transition initiated
* @retval         E_NOT_OK development or production error
*
*/
static Std_ReturnType Can_FlexCan_SetControllerToStartMode(  uint8 Controller,
                                                           const Can_ControlerDescriptorType* pCanControlerDescriptor)
{
    /* Variable for return status. */
    Std_ReturnType  eReturnValue = (Std_ReturnType)E_NOT_OK;
    /* Controller hardware offset on chip. */
    uint8           u8HwOffset = 0U;
    /* Timeout counter. */
    uint32          u32TotalElapsedTime = 0U;
    uint32          u32TempVar;

    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[Controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eReturnValue;
    }
    #endif
    /* Valid transitions to Start mode are only from Stop state. */
    if ( CAN_CS_STOPPED == Can_ControllerStatuses[Controller].ControllerState)
    {
                /* (CAN384) Each time the CAN controller state machine is triggered with the state transition value CAN_CS_STARTED, the function
        Can_SetControllerMode shall re-initialize the CAN controller with the same controller configuration set previously used by functions
        Can_ChangeBaudrate or Can_Init.*/
        if ((Std_ReturnType)E_OK == Can_FlexCan_InitController( Controller))
        {
            SchM_Enter_Can_CAN_EXCLUSIVE_AREA_13();

            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MDIS_U32);

            SchM_Exit_Can_CAN_EXCLUSIVE_AREA_13();

            u32TotalElapsedTime = 0U;
            u32TempVar = (uint32)0U;// PRQA S 2982
            do
            {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                u32TempVar = (REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_LPMACK_U32);
            } while ((u32TotalElapsedTime < Can_u32TicksDelayDuration) && ( 0x0U != u32TempVar));
            /* Exited from Disable Mode  (LPMACK = 0) */
            if ((uint32)0x0U == u32TempVar)
            {

#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
                /* [SWS_CAN_00498] The CAN driver shall deactivate Pretended Networking before the CAN Controller is started by SetControllerMode(CAN_CS_STARTED) */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                u32TempVar = REG_READ32 (FLEXCAN_MCR(u8HwOffset));
                if(FLEXCAN_PNET_ENABLE_U32 == (FLEXCAN_PNET_ENABLE_U32 & u32TempVar))
                {
                     /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                     /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    REG_WRITE32(FLEXCAN_MCR(u8HwOffset), ((~FLEXCAN_PNET_ENABLE_U32) & u32TempVar));
                    Can_ControllerStatuses[Controller].eCanIcomState = CAN_ICOM_DEACTIVATED;
                }
#endif
                /*
                (CAN261) The function Can_SetControllerMode(CAN_CS_STARTED) shall set the hardware registers in a way that makes the CAN controller participating on the network.

                */
                SchM_Enter_Can_CAN_EXCLUSIVE_AREA_13();

                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FRZ_U32);

                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_HALT_U32);
                MCAL_FAULT_INJECTION_POINT(CAN_FIP_5_CHANGE_LENGTH_FIELD);
                SchM_Exit_Can_CAN_EXCLUSIVE_AREA_13();

                /*
                (CAN196) The function Can_SetControllerMode shall enable interrupts that are needed in the new state.
                (CAN425)   Enabling of CAN interrupts shall not be executed, when CAN interrupts have been disabled by function CAN_DisableControllerInterrupts.
                 */

                if ( CAN_INTERRUPT_ENABLED == Can_ControllerStatuses[Controller].eInterruptMode )
                {
                    Can_FlexCan_EnableInterrupts(Controller, pCanControlerDescriptor);
                }
                /* (CAN262) The function Can_SetControllerMode(CAN_CS_STARTED) shall wait for limited time until the CAN controller is fully operational. Compare to CAN371. */

                u32TotalElapsedTime = 0U;

                u32TempVar = (uint32)0U; // PRQA S 2982
                do
                {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                u32TempVar = ( (uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & (FLEXCAN_MCR_FRZ_U32 | FLEXCAN_MCR_HALT_U32 | FLEXCAN_MCR_NOTRDY_U32));
                } while ((u32TotalElapsedTime < Can_u32TicksDelayDuration) && ( 0x0U != u32TempVar));

                MCAL_FAULT_INJECTION_POINT(CAN_FIP_6_CHANGE_LENGTH_FIELD);
                if ((uint32)0x0U == u32TempVar)
                {
                    #if (FLEXCAN_DMA_ENABLE == STD_ON)
                    Flexcan_Dma_Recv_Ready(Controller);
                    #endif
                    /* Set the Start State. */
                    Can_ControllerStatuses[Controller].ControllerState = CAN_CS_STARTED;
                    eReturnValue = (Std_ReturnType)E_OK;
                }
                else
                /* software timeout */
                {
                    eReturnValue = (Std_ReturnType)E_NOT_OK;
                }
            }
        }
    }
#if (CAN_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_SET_CONTROLLER_MODE, (uint8)CAN_E_TRANSITION);
    }
#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */
    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        CanIf_ControllerModeIndication(Controller, CAN_CS_STARTED);
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief          Service to Perform software triggered state transitions of the CAN controller State machine.
* @details        Transition controller to Sleep state/mode.
*
*                 This routine is called by:
*                  - Can_FlexCan_SetControllerMode()
*
* @param[in]      Controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
*
* @return         Std_ReturnType
* @retval         E_OK transition initiated
* @retval         E_NOT_OK development or production error
*
*/
static Std_ReturnType Can_FlexCan_SetControllerToSleepMode(  uint8 Controller )
{
    /* Variable for return status. */
    Std_ReturnType  eReturnValue = (Std_ReturnType)E_NOT_OK;
    uint8 u8HwOffset = CanStatic_pControlerDescriptors[Controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eReturnValue;
    }
    #endif
    /*
       (PR-MCAL-3057) The Can driver shall not create a development error if the CanIf requests a transision to a state that was already reached.
    */
    if ( CAN_CS_SLEEP == Can_ControllerStatuses[Controller].ControllerState )
    {
        /* If the controller is already in SLEEP state, return E_OK. */
        eReturnValue = (Std_ReturnType)E_OK;
    }
    else
    {

        /* Valid transitions to Sleep state are only from Stop state. */
        if ( CAN_CS_STOPPED == Can_ControllerStatuses[Controller].ControllerState)
        {
            /*[CAN290]If the CAN HW does not support a sleep mode, the function Can_SetControllerMode(CAN_CS_SLEEP) shall set the CAN controller to the logical sleep mode*/
            /*[CAN405] This logical sleep mode shall left only, if function Can_SetControllerMode(CAN_CS_WAKEUP) is called.*/
            eReturnValue = (Std_ReturnType)E_OK;
            Can_ControllerStatuses[Controller].ControllerState = CAN_CS_SLEEP;
            CanIf_ControllerModeIndication(Controller, CAN_CS_SLEEP);
        }
#if (CAN_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_SET_CONTROLLER_MODE, (uint8)CAN_E_TRANSITION);
        }
#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */
    }
    return eReturnValue;
}
/*================================================================================================*/
/**
* @brief          Service to write data into the Message buffer for transition
* @details        This routine is used in case enabled FD feature.
*
*                 This routine is called by:
*                  - Can_FlexCan_Write()
*
* @param[in]     u8CtrlId - The ID of Can controller
*                u16MBGlobalIndex - The index of HOH in the structure array which stores the information of configured HOHs
*                PduInfo - Pointer to SDU user memory, DLC and Identifier
*                bEnabledFD - Be TRUE if CAN FD is enabled, otherwise it is FALSE
*
* @return         Std_ReturnType
* @retval         E_OK transition initiated
* @retval         E_NOT_OK development or production error
*
*/
static Flexcan_Ip_StatusType Can_FlexCan_UpdateMB( uint8 u8CtrlId, uint16 u16MBGlobalIndex ,
                                                                const Can_PduType* PduInfo, boolean bEnabledFD
                                                            )
{
    /* Variable for return status. */
    Flexcan_Ip_StatusType eReturnValue = FLEXCAN_STATUS_BUSY;
    /* Variable for determining the IFLAG register for every MB: IFLAGx */
    uint8 u8IflagRegIndex = 0U;
    /* Variable for determining the mash bit in the IFLAGx register for current MB. */
    uint32 u32TempFlag = 0U;
    /* Variable for storing the value of IFLAG register. */
    uint32 u32IflagReg = 0U;
    /* Variable for byte index of the MB data. */
    uint8 u8MbDataByte = 0U;
    /* Variable for 4 byte temp MB data.*/
    uint32 u32DataWord = 0U;
    /* Variable for storing the ID of the MB from MB structure. */
    uint32 u32MbMessageId = 0U;
#if (CAN_FD_MODE_ENABLE == STD_ON)
    /*Can_Flexcan_aDataLengthMax, Can_Flexcan_aDataLengthMin, Can_Flexcan_aDataLengthMax index counter*/
    uint8 u8DataLengthCount = 0U;
    /* The length of data which will be filled in MB */
    uint8 u8RealDataLength = (uint8)8U;
    uint8 canfd_pad_data  = 0U;
#endif /* (CAN_FD_MODE_ENABLE == STD_ON) */
    /* Variable for storing the ConfigReg of the MB. */
    uint32 u32MbConfig = 0U;
    /* DLC offset value is 16*/
    uint8 u8DataLength = 0U;
    uint8 u8MbIndex;
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType pCanMbConfigContainer = NULL_PTR;
    #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
    PduInfoType PduInfoPtr;
    PduIdType TxPduId;
    #endif
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;

    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;

    pCanMbConfigContainer   = &(Can_pCurrentConfig->MBConfigContainer);
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
    u8MbIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;
    /* Calculate the index of the IFLAG register and bTxGuard (index=0 for MB32...MB63, index=1 for MB0...MB31, index=2 for MBO64 ... 96). */
    u8IflagRegIndex = (uint8)((uint8)u8MbIndex >> FLEXCAN_MB_SHIFT5BIT_U8);
    /* Get the content of IFLAG register for which corresponds this MB. */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u32IflagReg = REG_READ32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanIflag);// PRQA S 2843

    /* Calculate the bit in the IFLAG register. */
    u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);

    /* This MB is not signaled as used by another message. */
    if ( (uint32)0x0U == (u32IflagReg & u32TempFlag) )
    {
        /* Is the MB still empty? */
         /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
         /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
         /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        const uint32 MbCodeMask = (0U != (REG_READ32( FLEXCAN_MCR(u8HwOffset) ) & FLEXCAN_MCR_AEN_U32)) ? FLEXCAN_MBCS_CODE_U32 : FLEXCAN_MBCS_CODE_EXCEPT_BUSY_U32;
        if ( FLEXCAN_MBCS_CODETX_U32 == (uint32)(REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex))) & MbCodeMask) )
        {
            u32MbMessageId = (uint32)PduInfo->id;
            u32MbConfig = (FLEXCAN_MBCS_CODETX_U32 | FLEXCAN_MBCS_CODETXEN_U32 | FLEXCAN_MBCS_SRR_U32 );

            /* Get data length for normal tranmist */
            u8DataLength = (uint8)PduInfo->length;

            /* Set-up the MB content for Tx. Remember the PduId for reporting when the frame is transmitted. */
            Can_ControllerStatuses[u8CtrlId].u32TxPduId[u8MbIndex] = PduInfo->swPduHandle;

        #if (CAN_EXTENDEDID == STD_ON)
            if ( (u32MbMessageId & CANID_TYPE_EXTENDED_MASK) != (uint32)0U)
            {
                /* Set the IDE bit in the MBCS register of the MB */
                u32MbConfig |= FLEXCAN_MBCS_IDE_U32;
                /* Clear the MSB bit of the id - this is used for sending embedded information by CanIf to Can to say if it is an extended or standard message type. */
                u32MbMessageId &= (~CANID_TYPE_EXTENDED_MASK);
            }
            else
            {
        #endif /* (CAN_EXTENDEDID == STD_ON) */
                /* Standard ID - need to shift left 18 bits. */
            u32MbMessageId <<= FLEXCAN_STANDARD_ID_SHIFT_U32;
        #if (CAN_EXTENDEDID == STD_ON)
            }
        #endif /* (CAN_EXTENDEDID == STD_ON) */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
            REG_WRITE32( FLEXCAN_MB_ID((u8HwOffset), (uint32)(u16MBGlobalIndex)), (uint32)((u32MbMessageId) | ((REG_READ32(FLEXCAN_MB_ID((u8HwOffset), (uint32)(u16MBGlobalIndex)))) & 0xE0000000U) ));
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
            if ( (NULL_PTR == PduInfo->sdu) )
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                if((boolean)TRUE == Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex].CanTriggerTransmitEnable)
                {
                    /* this MB enabel the trigger transmit feature */
                    /* [SWS_CAN_00503] Can_Write() shall accept a null pointer as SDU
                            (Can_PduType.Can_SduPtrType = NULL) if the trigger transmit API is enabled
                            for this hardware object (CanTriggerTransmitEnable = TRUE). */
                    /* [SWS_CAN_00504] If the trigger transmit API is enabled for the hardware object, Can_Write() shall interpret a null pointer as SDU
                        (Can_PduType.Can_SduPtrType = NULL) as request for using the trigger transmit interface.
                        If so and the hardware object is free, Can_Write() shall call CanIf_TriggerTransmit() to acquire the PDU's data. */
                    TxPduId = PduInfo->swPduHandle;
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                    PduInfoPtr.SduLength = ((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8MBPayloadLength;

                    /* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Advisory Rule 12.1, Mixed mode arithmetic. */
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                    PduInfoPtr.SduDataPtr = (uint8 *)((pointerSizeType)(CAN_GET_BASE_ADDRESS(u8HwOffset)) + (uint32)(FLEXCAN_MB_OFFSET(u16MBGlobalIndex)) + 0x08U);
                    /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
                    if((Std_ReturnType)E_OK == CanIf_TriggerTransmit(TxPduId, &PduInfoPtr))
                    {
                        /* return value is OK */
                        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                        if(((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8MBPayloadLength >= (uint32)PduInfoPtr.SduLength)
                        {
                            /* get data length for triger transmit */
                            u8DataLength = (uint8)PduInfoPtr.SduLength;

                            eReturnValue = FLEXCAN_STATUS_SUCCESS;
                        }
                        else
                        {
                            eReturnValue = FLEXCAN_STATUS_ERROR;
                        }
                    }
                    else /* return value is NOT_OK */
                    {
                        /* [SWS_CAN_00506] If development error detection for CanDrv is enabled:
                            Can_Write() shall raise CAN_E_PARAM_POINTER and shall return E_NOT_OK if
                            the trigger transmit API (CanIf_TriggerTransmit()) returns E_NOT_OK. */
                        #if (CAN_DEV_ERROR_DETECT == STD_ON)
                            (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_WRITE, CAN_E_PARAM_POINTER);
                        #endif
                        eReturnValue = FLEXCAN_STATUS_ERROR;
                    }
                }
                else /* this MB do not enabel the trigger transmit feature */
                {
                    /* [SWS_CAN_00505] If development error detection for CanDrv is enabled:
                        Can_Write() shall raise CAN_E_PARAM_POINTER and shall return E_NOT_OK if
                        the trigger transmit API is disabled for this hardware object
                        (CanTriggerTransmitEnable = FALSE) and the SDU pointer inside PduInfo is a null
                        pointer. */
                        #if (CAN_DEV_ERROR_DETECT == STD_ON)
                            (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_WRITE, CAN_E_PARAM_POINTER);
                        #endif
                        eReturnValue = FLEXCAN_STATUS_ERROR;
                }
            }
            else /* sdu pointer is not null */
            {
        #endif
            /* Copy the data into the MB memory. The driver will not read from a null pointer SDU. */
            for ( u8MbDataByte = (uint8)0U; u8MbDataByte < u8DataLength; u8MbDataByte += 4U)
            {
                uint8 u8BytesToWrite = ((u8DataLength - u8MbDataByte) > 4U) ? 4U : (u8DataLength - u8MbDataByte);
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                if(Can_Flexcan_FD_IsEnable(u8CtrlId) == (boolean)FALSE)
                {
                    u32DataWord = 0;
                }
                else if ((Can_Flexcan_FD_IsEnable(u8CtrlId) == (boolean)TRUE) && ((u8BytesToWrite == 4U) || (u8DataLength <=8U)))
                {
                    /* CANFD byte is 4 byte aline or less 8 byte, no need add pad value byte*/
                    u32DataWord = 0;
                }
                else if ((Can_Flexcan_FD_IsEnable(u8CtrlId) == (boolean)TRUE) && ((u8BytesToWrite < 4U) && (u8DataLength > 8U)))
                {
                    u32DataWord = 0;
                    /* less 4 byte, add padding value */
                    canfd_pad_data = (Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex].u8FdPaddingValue);
                    #if (CPU_BYTE_ORDER==LOW_BYTE_FIRST)
                    for (uint8 i = 0; i < (4U - u8BytesToWrite); i++)
                    {
                        u32DataWord |= (uint32)canfd_pad_data << (8U * i); // LSB pad
                    }
                    #else
                    for (uint8 i = 0; i < (4U - u8BytesToWrite); i++)
                    {
                        u32DataWord |= (uint32)canfd_pad_data << (8U * (3U - i)); // MSB pad
                    }
                    #endif
                }
                else
                {
                    /*do nothing */
                }
                #else
                u32DataWord = 0;
                #endif

                #if (CPU_BYTE_ORDER==LOW_BYTE_FIRST)
                for (uint8 i = 0; i < u8BytesToWrite; i++) {
                    u32DataWord |= (uint32)(PduInfo->sdu)[u8MbDataByte + i] << (8U * (3U -i));}
                #else
                for (uint8 i = 0; i < u8BytesToWrite; i++) {
                    u32DataWord |= (uint32)(PduInfo->sdu)[u8MbDataByte + i] << (8U * i);}
                #endif
                REG_WRITE32(FLEXCAN_MB_DATA((uint32)(u8HwOffset), (uint32)(u16MBGlobalIndex), (uint32)(u8MbDataByte)),u32DataWord);
            }
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
            }
        #endif
#if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
            if (FLEXCAN_STATUS_ERROR != eReturnValue)
#endif
            {
            /* Calculate real data length to add padding value */
            #if (CAN_FD_MODE_ENABLE == STD_ON)
                if   (u8DataLength <= (uint8)Can_Flexcan_aDataLengthMax[0])
                {
            #endif /* (CAN_FD_MODE_ENABLE == STD_ON) */
                    u32MbConfig |= ((uint32)u8DataLength << FLEXCAN_MBCS_LENGTH_SHIFT_U32);
            #if (CAN_FD_MODE_ENABLE == STD_ON)
                    u8RealDataLength = u8DataLength;
                }
                else
                {
                    for (u8DataLengthCount = 1U; u8DataLengthCount < CAN_FLEXCAN_NUM_VAL_DLC_U8; u8DataLengthCount++)
                    {
                        if ((u8DataLength <= (uint8)Can_Flexcan_aDataLengthMax[u8DataLengthCount]) && (u8DataLength >= (uint8)Can_Flexcan_aDataLengthMin[u8DataLengthCount]))
                        {
                            u32MbConfig |= ((uint32)((uint32)CAN_FLEXCAN_MAX_PAYLOAD8_U8 + (uint32)u8DataLengthCount) << FLEXCAN_MBCS_LENGTH_SHIFT_U32);
                            u8RealDataLength = (uint8)Can_Flexcan_aDataLengthMax[u8DataLengthCount];
                        }
                    }
                }
            #endif /* (CAN_FD_MODE_ENABLE == STD_ON) */


            #if (CAN_FD_MODE_ENABLE == STD_ON)
                if ((boolean)TRUE == bEnabledFD)
                {
                    /* check to see if CanIf bit send from the user enables FD */
                    if ((((uint32)PduInfo->id) & (uint32)CANID_TYPE_FD_FRAME_MASK) == CANID_TYPE_FD_FRAME_MASK )
                    {
                        u32MbConfig |= FLEXCAN_MB_EDL_BRS_U32;
                    }
                    /* Add reserve padding byte according CANFD DLC rules*/
                    for (; u8MbDataByte < u8RealDataLength; u8MbDataByte += 4U)
                    {
                        u32DataWord = 0;
                        for (uint8 i = 0; i < 4U; i++) {
                            u32DataWord |= (uint32)canfd_pad_data << (8U * i);}
                        REG_WRITE32(FLEXCAN_MB_DATA((uint32)(u8HwOffset), (uint32)(u16MBGlobalIndex), (uint32)(u8MbDataByte)),u32DataWord);
                    }
                }
            #endif /* (CAN_FD_MODE_ENABLE == STD_ON) */
                /* Transmit the Data - now the data should be on Can Bus. Configure the DLC. */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex)), (uint32)(u32MbConfig));
                eReturnValue = FLEXCAN_STATUS_SUCCESS;
            }

        }
        else
        /* MB not empty anymore, preempting code has grabbed it before we managed to set the guard bit. Clear the guard bit. */
        {
            /*
            (CAN213) The function Can_Write shall perform no actions if the hardware transmit object is busy with another transmit request for an L-PDU that has higher priority than that for the current request:
                - The transmission of the L-PDU with higher priority shall not be cancelled and the function Can_Write is left without any actions.
                - The function Can_Write shall return CAN_BUSY.
            */
            /* MB not TX empty anymore, preempting code has grabbed it before we managed to set the guard bit. Clear the guard, end of critical section. */
            eReturnValue = FLEXCAN_STATUS_BUSY;
        }
    }
    else /* else of "if((uint32)0x0U==(u32IflagReg&u32TempFlag))" */
    /* MB is locked because it has the IFLAG bit set. */
    {
        /*
        The fact that the return value of the function is the same irrespective of whether the MB is locked out or busy with a lower prio message is a deficiency in the AutoSAR spec.
        CanIf has no way of telling whether the message was cancelled or not in the special case and a priority inversion can occur.
        */
        /*
        (CAN214) The function Can_Write shall return CAN_BUSY if a preemptive call of Can_Write has been issued, that could not be
        handled reentrant (i.e. a call with the same HTH).
        */
        eReturnValue = FLEXCAN_STATUS_BUSY;
    }

    (void)bEnabledFD;   /* Prevent compiler warning when CAN_FD is disabled */
    return eReturnValue;
}

#if ((CAN_TX_RX_INTR_SUPPORTED == STD_ON) || (CAN_TXPOLL_SUPPORTED == STD_ON))
/*================================================================================================*/
/**
* @brief          Local function for calling notification function to notify upper layer during Can_MainFunction_Write if polling is selected.
* @details        Processes Tx interrupt flags.
*
*               This routine is called by:
*                   - Can_FlexCan_ProcessTx()
*                   - Can_FlexCan_MainFunctionWrite()
*
* @param[in]      controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      u16MBGlobalIndex MB in the MBs' information structure to process.
*
* @pre            MB is configured for Tx.
* @post           CanIf is informed with cancellation or transmit success.
*
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
static void Can_FlexCan_ProcessTxPoll(const uint8 controller,\
                                    const    uint16 u16MBGlobalIndex, \
                                    const    uint32 u32TempFlag, \
                                    const    uint8 u8IflagRegIndex)
{
    /* Pointer to the MBs structure configuration. */
    Can_PtrMBConfigContainerType pCanMbConfigContainer = NULL_PTR;
    /* Variable for indexing the MBs. */
    uint8 u8MbIndex = 0U;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
#ifdef ERR_IPV_FLEXCAN_0015
    #if(ERR_IPV_FLEXCAN_0015==STD_ON)
    /* Variable for storing the value of IFLAG register. */
    uint32 u32IflagReg = 0U;
    #else
        #error : the define ERR_IPV_FLEXCAN_0015 must not be STD_OFF
    #endif
#endif

    /* Get the address of the MBConfigContainer in local pointer */
    pCanMbConfigContainer = &(Can_pCurrentConfig->MBConfigContainer);
    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used*/
    u8HwOffset = CanStatic_pControlerDescriptors[controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif

    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8MbIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;

#ifdef ERR_IPV_FLEXCAN_0015
    #if(ERR_IPV_FLEXCAN_0015==STD_ON)
    /* Get the content of IFLAG register for which corresponds this MB. */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u32IflagReg = REG_READ32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanIflag);// PRQA S 2843
    #else
        #error : the define ERR_IPV_FLEXCAN_0015 must not be STD_OFF
    #endif
#endif

    /* The interrupt flag is set, message was either transmitted or cancelled.
        This code does not check whether the bTxGuard is set.
        It does not have to do the check as it only operates on MBs with the interrupt flag set and CanWrite does not
        operate on MBs which have the interrupt flag set.
        Set the bTxGuard. */
    /*
        (CAN031) The function Can_MainFunction_Write shall perform the polling of TX confirmation and TX cancellation confirmation when CanTxProcessing is set to POLLING.
    */
#ifdef ERR_IPV_FLEXCAN_0015
    #if(ERR_IPV_FLEXCAN_0015==STD_ON)
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        if  ( (((uint32)(REG_READ32( FLEXCAN_MB((u8HwOffset), (u16MBGlobalIndex))) & (uint32)(FLEXCAN_MBCS_CODE_U32))) == FLEXCAN_MBCS_CODETX_U32) && \
            ( 0U != ((((uint32)0x01U) << (uint32)u8MbIndex) &  Can_ControllerStatuses[controller].u32TxCancelFlag[u8IflagRegIndex] )) \
            )
        {
        #if (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_64_U8)
            Can_ControllerStatuses[controller].u32TxCancelFlag[u8IflagRegIndex] &= (PduIdType)(~(((uint32)0x01U) << ((uint32)u8MbIndex)));
        #else
            Can_ControllerStatuses[controller].u32TxCancelFlag[u8IflagRegIndex] &= ~(((uint32)0x01U) << ((uint32)u8MbIndex));
        #endif
    #else
        #error : the define ERR_IPV_FLEXCAN_0015 must not be STD_OFF
    #endif
#else
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                const uint32 u32MbCodeMask_ISR = (0U != (REG_READ32( FLEXCAN_MCR(u8HwOffset) ) & FLEXCAN_MCR_AEN_U32)) ? FLEXCAN_MBCS_CODE_U32 : FLEXCAN_MBCS_CODE_EXCEPT_BUSY_U32;
                switch ( (uint32)(REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex))) & u32MbCodeMask_ISR) )
                {
#endif


        #ifdef ERR_IPV_FLEXCAN_0015
            #if(ERR_IPV_FLEXCAN_0015==STD_ON)
                }
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
                else if((((uint32)(REG_READ32( FLEXCAN_MB((u8HwOffset), (u16MBGlobalIndex))) & (uint32)(FLEXCAN_MBCS_CODE_U32))) == FLEXCAN_MBCS_CODETX_U32) && ((uint32)0x0U != (u32IflagReg & u32TempFlag)))
            #else
                #error : the define ERR_IPV_FLEXCAN_0015 must not be STD_OFF
            #endif
        #else
                        /* Frame was transmitted */
                    case ( FLEXCAN_MBCS_CODETX_U32 ):
        #endif
                {
                    /* Clear the interrupt flag - w1c. */
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    REG_WRITE32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanIflag, u32TempFlag);// PRQA S 2843

                    /*
                        (CAN058) The Can module interacts among other modules (eg. Diagnostic Event Manager (DEM), Development Error Tracer (DET)) with the CanIf module in a direct way.
                                The driver only sees the CanIf module as origin and destination.
                    */
                    CanIf_TxConfirmation( Can_ControllerStatuses[controller].u32TxPduId[u8MbIndex]);
                }
        #ifdef ERR_IPV_FLEXCAN_0015
            #if(ERR_IPV_FLEXCAN_0015==STD_ON)
                else /* error condition, this should never occur */
                {
                    /*This is left blank in oreder to respect MISRA rule 14.10*/
                }
            #else
                #error : the define ERR_IPV_FLEXCAN_0015  not be STD_OFF
            #endif
        #else
        break;
        default:
            /* Nothing to do. */
            break;
        } /* end switch */
        #endif
}/*Can_FlexCan_ProcessTxPoll*/
#endif
/*================================================================================================*/
/**
* @brief          Local function for calling notification function to notify upper during Can_MainFunction_Read if polling is selected and Rxfifo is disabled or doesn't supported.
* @details        Processes Rx interrupt flags.
                  This routine is called by:
                    - Can_FlexCan_ProcessRx() from Can_Flexcan.c file
*
* @param[in]      controller    CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      u16MBGlobalIndex: index of MB to process in the struct which stores information of MBs
*
* @pre            MB is configured for Rx.
* @post           Inform CanIf in case a data frame was received.
*
*
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */

static void Can_FlexCan_ProcessRxNormal(const uint8 controller, \
                                        const uint16 u16MBGlobalIndex, \
                                        const uint32 u32TempFlag,\
                                        const uint8 u8IflagRegIndex )
{
    uint32          u32TotalElapsedTime = 0U;
    /* Number of data bytes. */
    uint8      u8MbDataLength = 0U;
    /* Physical data bytes. */
    uint8      u8CanMbData[64];
    /* Index for data byte of MB. */
    uint8      u8DatabyteIndex = 0U;
    /* Variable for storing the Hrh. */
    Can_HwHandleType   u32MbHrh = 0U;
    /* Variables for storing the CanID. */
    Can_IdType u32MbMessageId = 0U;
    /* Controller hardware offset on chip. */
    uint8      u8HwOffset = 0U;
    /* Variable for storing the ConfigReg of the MB. */
    uint32     u32MbConfig = 0U;

    uint32 u32CanMbDataWord =0;
#if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* Variable for detect overflow event */
    /* VAR(boolean, AUTOMATIC)  bMbOver = (VAR(boolean, AUTOMATIC))FALSE;  */
#endif
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType pCanMbConfigContainer = NULL_PTR;
    /* Identifies the HRH and its corresponding CAN Con-troller. */
    Can_HwType Mailbox;
    /* Pointer to the received L-PDU. */
    PduInfoType  PduInfoPtr;

    pCanMbConfigContainer = &(Can_pCurrentConfig->MBConfigContainer);

    u8CanMbData[0U]=(uint8)0U;
    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    /*Check and wait if the BUSY code is set during the move-in process*/
    do
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32MbConfig = (uint32)REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex)));
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
    }
    while ((FLEXCAN_MBCS_CODERXBUSY_U32 == (u32MbConfig & FLEXCAN_MBCS_CODERXBUSY_U32)) && (u32TotalElapsedTime < Can_u32TicksDelayDuration));

#if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* CAN395: If the development error detection for the Can module is enabled, the Can module shall raise the error CAN_E_DATALOST in
            case of OVERWRITE or OVERRUN event detection.*/
    /* Check if a MBs used to receive data was overwrite */

    if(FLEXCAN_MBCS_CODERXOVRR_U32 == (u32MbConfig & FLEXCAN_MBCS_CODE_U32))
    {
            /* bMbOver = (VAR(boolean, AUTOMATIC))TRUE; */
        (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_MAIN_FUNCTION_READ, (uint8)CAN_E_DATALOST);
    }

#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */
    /* Create a local copy of the MB to ensure that it is locked out for minimum amount of time.
        Read the DLC; this read access also locks the MB. */
    u8MbDataLength = (uint8)( (u32MbConfig & FLEXCAN_MBCS_LENGTH_U32) >> FLEXCAN_MBCS_LENGTH_SHIFT_U32);

#if (CAN_FD_MODE_ENABLE == STD_ON)
    if   ((((uint8)u8MbDataLength)>=(uint8)FLEXCAN_DATA_LENGTH_MIN_U8) && (((uint8)u8MbDataLength)<=(uint8)FLEXCAN_DATA_LENGTH_MAX_U8)) //PRQA S 2995
    {
       u8MbDataLength = Can_Flexcan_aDataLengthMax[(uint8)u8MbDataLength - FLEXCAN_DATA_LENGTH_OFFSET_U8];
    }
#endif

    /* Prevents that a buffer overflow to be generated by a CAN bus error affecting length field */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if( u8MbDataLength > ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8MBPayloadLength )
    {
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u8MbDataLength = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8MBPayloadLength;
    }

    /* Get the ID of the message. For extended IDs the most significant bit mus tbe set - according to Can_IdType requirement - chapter8.2.4 of SWS CAN.*/
    if ((uint32)0x0U == (u32MbConfig & (uint32)FLEXCAN_MBCS_IDE_U32))
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32MbMessageId = (Can_IdType)((uint32)((REG_READ32( FLEXCAN_MB_ID((u8HwOffset), (uint32)(u16MBGlobalIndex))) & (uint32)(FLEXCAN_MBID_ID_STANDARD_U32)) >> (uint32)(18U)));
    }
    else
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32MbMessageId = (Can_IdType)((uint32)(REG_READ32( FLEXCAN_MB_ID((u8HwOffset), (uint32)(u16MBGlobalIndex))) & (uint32)(FLEXCAN_MBID_ID_EXTENDED_U32)) | CANID_TYPE_EXTENDED_MASK);
    }

    /* Get the ID of the message. For CANFD the most significant bit mus tbe set - according to Can_IdType requirement*/
    if ((uint32)0x0U != (u32MbConfig & (uint32)FLEXCAN_MBCS_EDL_U32))
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32MbMessageId |= CANID_TYPE_FD_FRAME_MASK;
    }
    /*
        (CAN060) Data mapping by CAN to memory is defined in a way that the CAN data byte which is sent out first is array element 0,
        the CAN data byte which is sent out last is array element 7.
        (CAN299) The Can module shall copy the L-SDU in a shadow buffer after reception, if the RX buffer cannot be protected (locked)
        by CAN Hardware against overwriting by a newly received message.
        (CAN300) The Can module shall copy the L-SDU in a shadow buffer, if the CAN Hardware is not globally accessible.
    */
    for ( u8DatabyteIndex = (uint8)0U; u8DatabyteIndex < u8MbDataLength; u8DatabyteIndex += (uint8)4U)
    {
        /* Copy the data  */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        uint8 u8BytesToRead = (u8MbDataLength - u8DatabyteIndex > 4U) ? 4U : (u8MbDataLength - u8DatabyteIndex);
        u32CanMbDataWord = REG_READ32(FLEXCAN_MB_DATA((uint32)(u8HwOffset), (uint32)(u16MBGlobalIndex),(u8DatabyteIndex)));
        for (uint8 i = 0; i < u8BytesToRead; i++)
        {
            u8CanMbData[u8DatabyteIndex + i] = (uint8)(u32CanMbDataWord >> (8U * (3U - i)));
        }
    }
    /* Determine Hrh of the message. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u32MbHrh = (Can_HwHandleType)((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u32HWObjID;

    /* Clear the interrupt flag - w1c. */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    REG_WRITE32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanIflag, u32TempFlag);// PRQA S 2843

    /* Release the internal lock. Reading the Free Running Timer is not mandatory. If not executed the MB remains locked,
        unless the CPU reads the C/S word of another MB.*/
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    REG_READ32( FLEXCAN_TIMER(u8HwOffset));

#if (CAN_LPDU_NOTIFICATION_ENABLE == STD_ON)
    /*[CAN444] If the L-PDU callout returns false, the L-PDU shall not be processed any further. */
    /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
    if ((boolean)TRUE == CanLPduReceiveCalloutFunction((uint8)u32MbHrh, u32MbMessageId, u8MbDataLength, u8CanMbData))
    {
#endif
        /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
        /* Standard/Extended CAN ID of CAN L-PDU */
        Mailbox.CanId = u32MbMessageId;
        /* ID of the corresponding Hardware Object Range */
        Mailbox.Hoh = u32MbHrh;
        /* ControllerId provided by CanIf clearly identify the corresponding controller */
        Mailbox.ControllerId = controller;
        /* length of the SDU in bytes */
        PduInfoPtr.SduLength = u8MbDataLength;
        /* pointer to the SDU (i.e. payload data) of the PDU */
         /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
        PduInfoPtr.SduDataPtr=&u8CanMbData[0];
         /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
        CanIf_RxIndication(&Mailbox, &PduInfoPtr );
#if (CAN_LPDU_NOTIFICATION_ENABLE == STD_ON)
    }
#endif

}

/*================================================================================================*/
/**
* @brief          Local function for calling notification function to notify upper during Can_MainFunction_Read if polling is selected and Rxfifo is supported and enabled.
* @details        Processes Rx interrupt flags.
                  This routine is called by:
                    - Can_FlexCan_ProcessRx() from Can_Flexcan.c file
*
* @param[in]      controller    CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      u16MBGlobalIndex: index of MB to process in the struct which stores information of MBs
*
* @pre            MB is configured for Rx.
* @post           Inform CanIf in case a data frame was received.
*
*
*/
#if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
static void Can_FlexCan_ProcessRxFifo(const uint8 controller,const uint8 u8MbIndex, const uint32  u32TempFlag)
{
    /* Number of data bytes. */
    uint8 u8MbDataLength = 0U;
    /* Physical data bytes. */
    uint8 u8CanMbData[64];
    /* Index for data byte of MB. */
    uint8 u8DatabyteIndex = 0U;
    /* Variable for storing the Hrh. */
    Can_HwHandleType u32MbHrh = 0U;
    /* Variables for storing the CanID. */
    Can_IdType u32MbMessageId = 0U;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Variable for storing the ConfigReg of the MB. */
    uint32 u32MbConfig = 0U;
    uint8 u8NumOfWord = 0U;
    uint8 u8WordIdx = 0U;
    uint32 u32MbAddress = 0U;
    uint32 u32RegVal = 0U;
    /* Variable for indexing all the MBs fron hardware unit chain (all controllers). */
    uint16 u16MBGlobalIndex = 0U;
    Can_PtrMBConfigContainerType pCanMbConfigContainer = NULL_PTR;
    /* Identifies the HRH and its corresponding CAN Con-troller. */
    Can_HwType Mailbox;
    /* Pointer to the received L-PDU. */
    PduInfoType PduInfoPtr;
    /* Index for browsing the available Rx MBs in FIFO's memory. */
    uint8 u8BrwMbIndex = 0U;

    pCanMbConfigContainer   = &(Can_pCurrentConfig->MBConfigContainer);

    u8CanMbData[0U]=(uint8)0U;

    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    /* ********************* Phase1 ********************* */
    /* Check if "mbindex" corresponds to flags for Int Fifo status: Overflow or Warning.
                If Fifo is disabled, then current flags are normal MB interrupt bits. */
    if ( FLEXCAN_FIFOOVERFLOW_INT_INDEX_U8 == (uint32)u8MbIndex )
    {
        /* Call the handling routine for Overflow fifo event. */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used*/
        if ( NULL_PTR != Can_pControlerDescriptors[controller].Can_RxFifoOverflowNotification )
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used*/
            Can_pControlerDescriptors[controller].Can_RxFifoOverflowNotification();
        }
        #if (CAN_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_MAIN_FUNCTION_READ, (uint8)CAN_E_DATALOST);
        #endif
        /*Clear the interrupt status flag for FIFO Overflow*/
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_WRITE32( FLEXCAN_IFLAG1(u8HwOffset), (uint32)FLEXCAN_FIFO_OVERFLOW_INT_MASK_U32);
    }

    if ( FLEXCAN_FIFOWARNING_INT_INDEX_U8 == (uint32)u8MbIndex )
    {
        /* Call Rx FIFO warning Notification. */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if ( NULL_PTR != Can_pControlerDescriptors[controller].Can_RxFifoWarningNotification )
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used*/
            Can_pControlerDescriptors[controller].Can_RxFifoWarningNotification();
        }

        /*Clear the interrupt status flag for FIFO warning */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_WRITE32( FLEXCAN_IFLAG1(u8HwOffset), (uint32)FLEXCAN_FIFO_WARNING_INT_MASK_U32);
    }

    if ( FLEXCAN_FIFOFRAME_INT_INDEX_U8 == (uint32)u8MbIndex )
    {
        /* Find the index of first HOH of this controller */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u16MBGlobalIndex = Can_pControlerDescriptors[controller].Can_u16RxFiFoHrhFirst;
        do
        {
            MCAL_FAULT_INJECTION_POINT(CAN_FIP_3_CHANGE_LENGTH_FIELD);
            /* ********************* Phase2 ********************* */
            /* Create a local copy of the MB to ensure that it is locked out for minimum amount of time.
                Read the DLC; this read access also locks the MB. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u32MbConfig = (uint32)REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex)));
            u8MbDataLength = (uint8)( (u32MbConfig & FLEXCAN_MBCS_LENGTH_U32) >> FLEXCAN_MBCS_LENGTH_SHIFT_U32);
            /* Prevents that a buffer overflow to be generated by a CAN bus error affecting length field */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if( u8MbDataLength > ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8MBPayloadLength )
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u8MbDataLength = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8MBPayloadLength;
            }

            /* Get the ID of the message.
              For extended IDs the most significant bit mus tbe set - according to Can_IdType requirement - chapter8.2.4 of SWS CAN.*/
            /* condition to test */
            if ((uint32)0x0U == (u32MbConfig & (uint32)FLEXCAN_MBCS_IDE_U32))
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u32MbMessageId = (Can_IdType)((uint32)((REG_READ32( FLEXCAN_MB_ID((u8HwOffset), (uint32)(u16MBGlobalIndex)) ) & (uint32)(FLEXCAN_MBID_ID_STANDARD_U32)) >> (uint32)(18U)));
            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u32MbMessageId = (Can_IdType)((uint32)(REG_READ32( FLEXCAN_MB_ID((u8HwOffset), (uint32)(u16MBGlobalIndex)) ) & (uint32)(FLEXCAN_MBID_ID_EXTENDED_U32)) | CANID_TYPE_EXTENDED_MASK);
            }

            /*
               (CAN060) Data mapping by CAN to memory is defined in a way that the CAN data byte which is sent out first is array element 0,
                       the CAN data byte which is sent out last is array element 7.
               (CAN299) The Can module shall copy the L-SDU in a shadow buffer after reception, if the RX buffer cannot be protected (locked)
                       by CAN Hardware against overwriting by a newly received message.
               (CAN300) The Can module shall copy the L-SDU in a shadow buffer, if the CAN Hardware is not globally accessible.
            */

            /* First: Read number of words (multiple of 4) */
            u8NumOfWord = u8MbDataLength >> 2U;
            /* remainder by 4 */
            if ((uint8)0U != (u8MbDataLength & FLEXCAN_MASK_2BITS_U8))
            {
                u8NumOfWord++;
            }
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u32MbAddress = FLEXCAN_MB(u8HwOffset, u16MBGlobalIndex) + (uint32)8U;
            /*
            (CAN059) Data mapping by CAN to memory is defined in a way that the CAN data byte which is sent out first is array element 0,
                the CAN data byte which is sent out last is array element 7.
            */
            u8DatabyteIndex = 0U;
            for (u8WordIdx = 0U; u8WordIdx < u8NumOfWord; u8WordIdx++)
            {
                /* Copy the data  */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u32RegVal = REG_AREAD32(u32MbAddress, (uint32)u8WordIdx);
                u8CanMbData[u8DatabyteIndex] = (uint8)((u32RegVal >> 24U) & ((uint32)0xFF));
                u8CanMbData[u8DatabyteIndex + (uint8)1U] = (uint8)((u32RegVal >> 16U) & ((uint32)0xFF));
                u8CanMbData[u8DatabyteIndex + (uint8)2U] = (uint8)((u32RegVal >> 8U) & ((uint32)0xFF));
                u8CanMbData[u8DatabyteIndex + (uint8)3U] = (uint8)((u32RegVal) & ((uint32)0xFF));
                u8DatabyteIndex += 4U;
            }
            /* Determine Hrh of the message. */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u32MbHrh = (Can_HwHandleType)((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u32HWObjID;

            /* Clear the interrupt flag - w1c. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32(Can_IflagImask[FLEXCAN_IMASK1_INDEX_U8][u8HwOffset].u32CanIflag, u32TempFlag);// PRQA S 2843

            /* Release the internal lock. Reading the Free Running Timer is not mandatory. If not executed the MB remains locked,
                unless the CPU reads the C/S word of another MB.*/
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_READ32( FLEXCAN_TIMER(u8HwOffset));

        #if (CAN_LPDU_NOTIFICATION_ENABLE == STD_ON)
             /*[CAN444] If the L-PDU callout returns false, the L-PDU shall not be processed any further. */

            /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
            if ((boolean)TRUE == CanLPduReceiveCalloutFunction((uint8)u32MbHrh, u32MbMessageId, u8MbDataLength, u8CanMbData))
            {
        #endif
                 /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
                /* Standard/Extended CAN ID of CAN L-PDU */
                Mailbox.CanId = u32MbMessageId;
                /* ID of the corresponding Hardware Object Range */
                Mailbox.Hoh = u32MbHrh;
                /* ControllerId provided by CanIf clearly identify the corresponding controller */
                Mailbox.ControllerId = controller;
                /* length of the SDU in bytes */
                PduInfoPtr.SduLength = u8MbDataLength;
                /* pointer to the SDU (i.e. payload data) of the PDU */
                 /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
                PduInfoPtr.SduDataPtr=&u8CanMbData[0];
                 /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
                CanIf_RxIndication(&Mailbox, &PduInfoPtr );
        #if (CAN_LPDU_NOTIFICATION_ENABLE == STD_ON)
            }
        #endif
            u8BrwMbIndex++;

        /* Processing all available received MBs in FIFO until FIFO is empty or the number of while loop reaches to the FLEXCAN_FIFO_DEPTH_UNIT_U8 times of the FIFO's depth */
        /* Get the content of IFLAG register for which corresponds this MB. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        } while( ((REG_READ32(Can_IflagImask[FLEXCAN_IMASK1_INDEX_U8][u8HwOffset].u32CanIflag) & u32TempFlag) != 0U) &&
                 ((FLEXCAN_FIFO_DEPTH_UNIT_U8 * FLEXCAN_FIFO_DEPTH_U8) > u8BrwMbIndex )
               );
    }

}
#endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */

/*================================================================================================*/

/**
* @brief          Can_FlexCan_ValidHth servers Can_FlexCan_Write to check the conditions on the Hth used.
* @details        The function is available if the development error detection for the Can module is enabled .
*                 and it shall report the errors if the conditions on Hth is not satisfied.
*
* @param[in]      Hth information which HW-transmit handle shall be used for transmit.
*                 Implicitly this is also the information about the controller to use
*                 because the Hth numbers are unique inside one hardware unit.
* @param[in]      PduInfo Pointer to SDU user memory, DLC and Identifier
* @param[in]      u16MBGlobalIndex - the index of the Hth in the array recording the HOH's information .
* @param[in]      bEnabledFD indicates if the FD feature is supported and enabled.
*                   + bEnabledFD = TRUE: indicates the FD feature is supported and enabled
*                   + bEnabledFD = FALSE: indicates the FD feature is not supported or enabled
*
* @return         A Std_ReturnType value
* @retval         E_OK if all conditions are satisfied
* @retval         E_NOT_OK if development error is occurred
*
*/
#if (CAN_DEV_ERROR_DETECT == STD_ON)

static Std_ReturnType Can_FlexCan_ValidHth
                                        (
                                            const Can_PduType* PduInfo,
                                            uint16 u16MBGlobalIndex,
                                            boolean bEnabledFD
                                        )
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK;
#if (CAN_FD_MODE_ENABLE == STD_ON)
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType pCanMbConfigContainer = NULL_PTR;

    pCanMbConfigContainer   = &(Can_pCurrentConfig->MBConfigContainer);

    /* Report error if length > 8 bytes. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if ( \
            ((PduInfo->length) > ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8MBPayloadLength) || \
            ( ((boolean) FALSE == bEnabledFD) && ((PduInfo->length) > (uint8)8U) ) || \
            (( (PduInfo->length) > (uint8)8U )) \
       )
    {
        /*
           (CAN218) If development error detection for the Can module is enabled: The function Can_Write shall raise the
                   error CAN_E_PARAM_DATA_LENGTH if the length is more than 8 byte.
        */

            (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_WRITE, (uint8)CAN_E_PARAM_DATA_LENGTH);
            eReturnValue = (Std_ReturnType)E_NOT_OK;
    }
#else /* if(CAN_FD_MODE_ENABLE == STD_OFF) */
    if ( (PduInfo->length) > 8U )
    {
        /*
           (CAN218) If development error detection for the Can module is enabled: The function Can_Write shall raise the
                   error CAN_E_PARAM_DATA_LENGTH if the length is more than 8 byte.
        */

        (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_WRITE, (uint8)CAN_E_PARAM_DATA_LENGTH);
        eReturnValue = (Std_ReturnType)E_NOT_OK;
    }
#endif /* (CAN_FD_MODE_ENABLE == STD_ON) */

    (void)bEnabledFD;   /* Prevent compiler warning when CAN_FD is disabled */
    (void)u16MBGlobalIndex; /* Prevent compiler warning when CAN_FD is disabled */
    return eReturnValue;
}
#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */

/*================================================================================================*/
/**
* @brief          Service for putting the controller into Freeze Mode
* @details        Service for putting the controller into Freeze Mode
*
* @param[in]      Controller: The Can controller configured
*
*/
static Std_ReturnType Can_FlexCan_GotoFreezeMode( uint8 u8HwOffset)
{

    /* Variable for return status. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eReturnValue;
    }
    #endif
    /* Timeout counter. */
    uint32 u32TotalElapsedTime = 0U;
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_03();
    /* Go to Freeze mode through setting both CAN_MCR[FRZ] and CAN_MCR[HALT] to 1 */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FRZ_U32);

    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_HALT_U32);

    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_03();

    /* Check whether the controller is in Low power mode (CAN_MCR[MDIS] = 1 - Module Disable). If it is, clear it to 0 to enable the module*/
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if ( FLEXCAN_MCR_MDIS_U32 == ((uint32)(REG_READ32( FLEXCAN_MCR(u8HwOffset))) & FLEXCAN_MCR_MDIS_U32) )
    {
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_03();
        /* Clear CAN_MCR[MDIS] to enable Can module. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MDIS_U32);

        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_03();
    }

    /* Poll the MCR register until CAN_MCR[FRZACK] (Freeze Mode Acknowledge) is set to 1 or timeout is reached */
    u32TotalElapsedTime = 0U;

    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    while ( (FLEXCAN_MCR_FRZACK_U32 != ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_FRZACK_U32)) && \
            (u32TotalElapsedTime < Can_u32TicksDelayDuration) \
          )
    {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
    }

    /* If the timeout is reached, then request a Soft Reset */
    if (u32TotalElapsedTime >= Can_u32TicksDelayDuration)
    {
        /* Set CAN_MCR[SOFTRST] to 1 for a Soft Reset request */
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_03();
        /* Execute Controller Reset. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_SOFTRST_U32);
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_03();

        u32TotalElapsedTime = 0U;

        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        while ( (FLEXCAN_MCR_SOFTRST_U32 != ((uint32)(REG_READ32( FLEXCAN_MCR(u8HwOffset))) & FLEXCAN_MCR_SOFTRST_U32)) && \
                (u32TotalElapsedTime < Can_u32TicksDelayDuration) \
              )
        {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
        }

        if (u32TotalElapsedTime < Can_u32TicksDelayDuration)
        {
            /* Re-configure MCR_SUPV bit because this bis is reset by Soft reset */
#ifdef CAN_ENABLE_USER_MODE_SUPPORT
    #if (STD_ON == CAN_ENABLE_USER_MODE_SUPPORT)
            SchM_Enter_Can_CAN_EXCLUSIVE_AREA_03();
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_SUPV_U32);
            SchM_Exit_Can_CAN_EXCLUSIVE_AREA_03();
    #endif
#endif
            eReturnValue = (Std_ReturnType)E_OK;
        }
        /* Else if the timeout is reached -> return E_NOT_OK */
        /* else {eReturnValue = (Std_ReturnType)E_NOT_OK;} */
    }
    else
    {
        eReturnValue = (Std_ReturnType)E_OK;
    }

    return (eReturnValue);
}
#if (FLEXCAN_DMA_ENABLE == STD_ON)
/**
* @brief          Service for putting the controller Exit Freeze Mode
* @details        Service for putting the controller Exit Freeze Mode
*
* @param[in]      Controller: The Can controller configured
*
*/
static Flexcan_Ip_StatusType Can_FlexCan_ExitFreezeMode(uint8 u8HwOffset)
{
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return FLEXCAN_STATUS_ERROR;
    }
    #endif
    /* Timeout counter. */
    uint32 u32TotalElapsedTime = 0U;
    Flexcan_Ip_StatusType ReturnValue = FLEXCAN_STATUS_SUCCESS;

    /* Start critical section: implementation depends on integrator */
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_18();
    REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_HALT_U32);
    REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FRZ_U32);
    /* End critical section: implementation depends on integrator */
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_18();
    /* Wait till exit freeze mode */

    while (((((uint32)(REG_READ32(FLEXCAN_MCR(u8HwOffset))) & FLEXCAN_MCR_FRZACK_U32) >> FLEXCAN_MCR_FRZACK_SHIFT) != 0U) && \
    (u32TotalElapsedTime < Can_u32TicksDelayDuration))
    {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
            u32TotalElapsedTime++;
        #else
            Mcal_DelayUs(1);
            u32TotalElapsedTime++;
        #endif
    }

    if (u32TotalElapsedTime >= Can_u32TicksDelayDuration)
    {
        ReturnValue = FLEXCAN_STATUS_TIMEOUT;
    }
    else
    {
        ReturnValue = FLEXCAN_STATUS_SUCCESS;
    }
    return (ReturnValue);
}
#endif
/*================================================================================================*/
/**
* @brief          Service for the clock source selection
* @details        This function services for selecting the clock source to the CAN Protocol Engine (PE) to be either the peripheral clock or the oscillator clock
*
* @param[in]      Controller: The Can controller configured
*
*/
#ifdef CAN_FLEXCAN_CLKSRC_AVAILABLE
static Std_ReturnType Can_FlexCan_SellectClockSource( uint8 u8Controller, uint8 u8HwOffset, uint8 u8BaudrateIndex )
{
    /* Variable for return status. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;
    uint32 u32ValueControlRegister = 0U;
    uint32 u32TotalElapsedTime = 0U;

    /* Disable module to configure clock source (if it is supported)*/
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_09();
     /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
     /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MDIS_U32);

    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_09();
    /* Load local time-out variable with configured time-out value*/
    u32TotalElapsedTime = 0U;

    /* After controller disable, wait until low power mode acknowledgement bit to set*/
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    while ( (FLEXCAN_MCR_LPMACK_U32 != ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_LPMACK_U32)) && \
            (u32TotalElapsedTime < Can_u32TicksDelayDuration) \
          )
    {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
    }

    if (u32TotalElapsedTime < Can_u32TicksDelayDuration)
    {
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32ValueControlRegister = CanStatic_pControlerDescriptors[u8Controller].pStaticControllerCtrlConfigsPtr->u32ControlRegister;

        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_09();
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_WRITE32( FLEXCAN_CTRL(u8HwOffset), (uint32)(((uint32)(u32ValueControlRegister & FLEXCAN_CTRL_CLKSRC_MASK_U32)) & FLEXCAN_CTRL_CONFIG_MASK_U32));
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MDIS_U32);
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_09();

        eReturnValue = (Std_ReturnType)E_OK;
    }

    return (eReturnValue);
}
#endif /* CAN_FLEXCAN_CLKSRC_AVAILABLE */

/*================================================================================================*/
/**
* @brief          Service for reset the controller.
* @details        Re-initialization must start with a reset (soft).
*                 This routine is called by:
*                  - Can_FlexCan_InitController() from Can_FlexCan.c file.
*
* @param[in]      u8HwOffset: The hardware offset for the used controller.
*
* @post           Controller is enabled and reset.
*
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
static Std_ReturnType Can_FlexCan_ResetController( uint8 u8HwOffset)
{
    /* Variable for return status. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;
    /* Timeout counter. */
    uint32 u32TotalElapsedTime = 0U;

    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_04();
    /* Execute Controller Reset. */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_SOFTRST_U32);// PRQA S 2842
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_04();

    /* Wait the Reset end off. */
    u32TotalElapsedTime = 0U;

    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    // PRQA S 2842 ++
    while ( (FLEXCAN_MCR_SOFTRST_U32 == ((uint32)(REG_READ32( FLEXCAN_MCR(u8HwOffset))) & FLEXCAN_MCR_SOFTRST_U32)) && \
            (u32TotalElapsedTime < Can_u32TicksDelayDuration) \
          )
    {
        /* MCR[SOFT_RST] still set -> reset in progress. */
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
    }
    // PRQA S 2842 --
    if (u32TotalElapsedTime < Can_u32TicksDelayDuration)
    {
        /* Re-configure MCR_SUPV bit because this bis is reset by Soft reset */
#ifdef CAN_ENABLE_USER_MODE_SUPPORT
#if (STD_ON == CAN_ENABLE_USER_MODE_SUPPORT)
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_SUPV_U32);
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();
#endif
#endif
        /* Clear Control 1 register */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        REG_WRITE32(FLEXCAN_CTRL(u8HwOffset), FLEXCAN_CTRL_DEFAULT_VALUE_U32);// PRQA S 2842
        /* Clear Control 2 register */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        REG_WRITE32(FLEXCAN_CTRL2(u8HwOffset), FLEXCAN_CTRL2_DEFAULT_VALUE_U32);// PRQA S 2842
        /* Clear Bit Timing register */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        REG_WRITE32(FLEXCAN_CBT(u8HwOffset), FLEXCAN_CBT_DEFAULT_VALUE_U32);// PRQA S 2842
        if ((((uint32)1U << u8HwOffset) & CAN_FD_CONTROLLER_SUPPORTED) != 0U)
        {
            /* Clear FD Control register */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            REG_WRITE32(FLEXCAN_FDCTRL(u8HwOffset), FLEXCAN_FDCTRL_DEFAULT_VALUE_U32);
            /* Clear FD Bit Timing register */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            REG_WRITE32(FLEXCAN_FDCBT(u8HwOffset), FLEXCAN_FDCBT_DEFAULT_VALUE_U32);
        }
        eReturnValue = (Std_ReturnType)E_OK;
    }

    return (eReturnValue);
}


/*!
 * @brief Set the Extended Time Segment are enabled or disabled.
 *
 * @param   u8CtrlId    The FlexCAN ID
 * @param   enableCBT Enable/Disable use of Extent Time Segments
 */
static inline void FlexCAN_EnableExtCbt(uint8 u8CtrlId, boolean enableCBT)
{
    uint8 u8HwOffset = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    if ((boolean)TRUE == enableCBT)
    {
        REG_BIT_SET32(FLEXCAN_CBT(u8HwOffset),FLEXCAN_CBT_BTF_MASK_U32);
    }
    else
    {
        REG_BIT_CLEAR32(FLEXCAN_CBT(u8HwOffset),FLEXCAN_CBT_BTF_MASK_U32);
    }
}

/*!
 * @brief Set  CAN bit timing  are enabled or disabled. when CAN_FD IS enbale, always set CAN_CBT.BTF enable used when classic CAN
 *
 * @param   u8CtrlId    The FlexCAN ID
 * @param   enableCBT Enable/Disable use of
 */
static inline void FlexCAN_EnhCbtEnable(uint8 u8CtrlId, boolean enableCBT)
{
    uint8 u8HwOffset = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    if ((boolean)TRUE == enableCBT)
    {
        REG_BIT_SET32(FLEXCAN_CTRL2(u8HwOffset),FLEXCAN_CTRL2_BTEEN_U32);
    }
    else
    {
        REG_BIT_CLEAR32(FLEXCAN_CTRL2(u8HwOffset),FLEXCAN_CTRL2_BTEEN_U32);
    }
}

/**
 * @brief Configures Transmitter Delay Compensation (TDC) offset parameters
 *
 * @param[in] u8CtrlId      Controller ID
 * @param[in] enable       Enable/disable TDC functionality
 * @param[in] tdc_offset   TDC offset value (0-127)
 *
 * @note When enabled:
 *       - Sets FLEXCAN_FDCTRL_TDCEN bit
 *       - Programs TDCOFF field with specified offset
 *       - Affects CAN FD frame transmission timing
 * @note Hardware register access protected by atomic operations
 */
static inline void FlexCAN_SetTDCOffset(uint8 u8CtrlId,boolean enable,uint8 tdc_offset)
{
    uint32 fdctrl_tmp;
    uint8 u8HwOffset = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    fdctrl_tmp = REG_READ32(FLEXCAN_FDCTRL(u8HwOffset));
    fdctrl_tmp &= ~(FLEXCAN_FDCTRL_TDCEN_U32 | FLEXCAN_FDCTRL_TDCOFF_U32);
    if (enable == (boolean)TRUE)
    {
        fdctrl_tmp = fdctrl_tmp | FLEXCAN_FDCTRL_TDCEN_U32;
        fdctrl_tmp = fdctrl_tmp | FLEXCAN_FDCTRL_TDCOFF(tdc_offset);
    }
    REG_WRITE32(FLEXCAN_FDCTRL(u8HwOffset), fdctrl_tmp);
}

/*!
 * @brief Enables/Disables the Transceiver Delay Compensation feature and sets
 * the Transceiver Delay Compensation Offset (offset value to be added to the
 * measured transceiver's loop delay in order to define the position of the
 * delayed comparison point when bit rate switching is active).
 *
 * @param   u8CtrlId Controller ID
 * @param   enable Enable/Disable Transceiver Delay Compensation
 * @param   enhance_tdc_offset Transceiver Delay Compensation Offset
 */
static inline void FlexCAN_SetEnhancedTDCOffset(uint8 u8CtrlId, boolean enable,uint8 enhance_tdc_offset)
{
    uint8 u8HwOffset = 0U;
    uint32 temp_etdc;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    temp_etdc = REG_READ32(FLEXCAN_ETDC(u8HwOffset));
    temp_etdc &= ~(FLEXCAN_ETDC_ETDCEN_MASK | FLEXCAN_ETDC_ETDCOFF_MASK);
    if ((enable) == (boolean)TRUE)
    {
        temp_etdc = temp_etdc | FLEXCAN_ETDC_ETDCEN_MASK;
        temp_etdc = temp_etdc | FLEXCAN_ETDC_ETDCOFF(enhance_tdc_offset);
    }
    REG_WRITE32(FLEXCAN_ETDC(u8HwOffset), temp_etdc);
}
/**
 * @brief Configures enhanced nominal timing segments for CAN FD
 *
 * @param[in] u8CtrlId Controller ID
 * @param[in] timeSeg Pointer to timing configuration structure containing:
 *             - phaseSeg1: Phase buffer segment 1 (0-63)
 *             - phaseSeg2: Phase buffer segment 2 (0-63)
 *             - rJumpwidth: Resynchronization jump width (0-63)
 *             - preDivider: Clock prescaler (0-255)
 *             - propSeg: Propagation time segment (0-127)
 *
 * @note This function programs both ENCBT (Enhanced Nominal Bit Timing) and
 *       EPRS (Enhanced Prescaler) registers for CAN FD nominal timing.
 *       The NTSEG1 calculation includes (phaseSeg1 + propSeg + 1) to account
 *       for the minimum required time quantum.
 */
static inline void FlexCAN_SetEnhancedNominalTimeSegments(uint8 u8CtrlId, const Can_TimeSegmentType * timeSeg)
{
    uint8 u8HwOffset = 0U;
    uint32 temp_encbt = 0U;
    uint32 temp_eprs = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    REG_BIT_CLEAR32(FLEXCAN_ENCBT(u8HwOffset),FLEXCAN_ENCBT_NTSEG1_MASK);
    REG_BIT_CLEAR32(FLEXCAN_ENCBT(u8HwOffset),FLEXCAN_ENCBT_NTSEG2_MASK);
    REG_BIT_CLEAR32(FLEXCAN_ENCBT(u8HwOffset),FLEXCAN_ENCBT_NRJW_MASK);

    REG_BIT_CLEAR32(FLEXCAN_EPRS(u8HwOffset),FLEXCAN_EPRS_ENPRESDIV_MASK);

    temp_encbt = REG_READ32(FLEXCAN_ENCBT(u8HwOffset));
    temp_eprs = REG_READ32(FLEXCAN_EPRS(u8HwOffset));

    temp_encbt = (temp_encbt |(FLEXCAN_ENCBT_NTSEG1(timeSeg->Can_PhaseSeg1 + timeSeg->Can_PropSeg + 1U) |
                                    FLEXCAN_ENCBT_NTSEG2(timeSeg->Can_PhaseSeg2) |
                                    FLEXCAN_ENCBT_NRJW(timeSeg->Can_ResyncJumpWidth)));
    REG_WRITE32(FLEXCAN_ENCBT(u8HwOffset), temp_encbt);

    temp_eprs |= FLEXCAN_EPRS_ENPRESDIV(timeSeg->Can_Prescaler);
    REG_WRITE32(FLEXCAN_EPRS(u8HwOffset), temp_eprs);
}
/**
 * @brief Configures enhanced data phase timing segments for CAN FD
 *
 * @param[in] u8CtrlId Controller ID
 * @param[in] timeSeg Pointer to timing configuration structure containing:
 *             - phaseSeg1: Phase buffer segment 1 (0-63)
 *             - phaseSeg2: Phase buffer segment 2 (0-63)
 *             - rJumpwidth: Resynchronization jump width (0-63)
 *             - preDivider: Clock prescaler (0-255)
 *             - propSeg: Propagation time segment (0-127)
 *
 * @note This function programs both EDCBT (Enhanced Data Bit Timing) and
 *       EPRS (Enhanced Prescaler) registers for CAN FD data phase timing.
 */
static inline void FlexCAN_SetEnhancedDataTimeSegments(uint8 u8CtrlId, const Can_TimeSegmentType * timeSeg)
{
    uint8 u8HwOffset = 0U;
    uint32 temp_edcbt = 0U;
    uint32 temp_eprs = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    REG_BIT_CLEAR32(FLEXCAN_EDCBT(u8HwOffset),FLEXCAN_EDCBT_DTSEG1_MASK);
    REG_BIT_CLEAR32(FLEXCAN_EDCBT(u8HwOffset),FLEXCAN_EDCBT_DTSEG2_MASK);
    REG_BIT_CLEAR32(FLEXCAN_EDCBT(u8HwOffset),FLEXCAN_EDCBT_DRJW_MASK);

    REG_BIT_CLEAR32(FLEXCAN_EPRS(u8HwOffset),FLEXCAN_EPRS_EDPRESDIV_MASK);

    temp_edcbt = REG_READ32(FLEXCAN_EDCBT(u8HwOffset));
    temp_eprs = REG_READ32(FLEXCAN_EPRS(u8HwOffset));

    temp_edcbt = (temp_edcbt |(FLEXCAN_EDCBT_DTSEG1(timeSeg->Can_PhaseSeg1 + timeSeg->Can_PropSeg) |
                                FLEXCAN_EDCBT_DTSEG2(timeSeg->Can_PhaseSeg2) |
                                FLEXCAN_EDCBT_DRJW(timeSeg->Can_ResyncJumpWidth)));

    REG_WRITE32(FLEXCAN_EDCBT(u8HwOffset), temp_edcbt);

    temp_eprs |= FLEXCAN_EPRS_EDPRESDIV(timeSeg->Can_Prescaler);
    REG_WRITE32(FLEXCAN_EPRS(u8HwOffset), temp_eprs);
}

/**
 * @brief Configures extended CAN controller timing segments for setting up extended bit rate.
 *
 * @param[in] u8CtrlId Controller ID
 * @param[in] timeSeg Pointer to timing configuration structure containing:
 *             - propSeg: Propagation time segment (0-127)
 *             - phaseSeg1: Phase buffer segment 1 (0-63)
 *             - phaseSeg2: Phase buffer segment 2 (0-63)
 *             - rJumpwidth: Resynchronization jump width (0-63)
 *             - preDivider: Clock prescaler (0-255)
 *
 * @note This function programs the FLEXCAN_CBT register with extended
 *       bit timing parameters when CBT mode is enabled.
 */
static inline void FlexCAN_SetExtendedTimeSegments(uint8 u8CtrlId, const Can_TimeSegmentType * timeSeg)
{
    uint8 u8HwOffset = 0U;
    uint32 temp_cbt = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    /* If extended bit time definitions are enabled, use CBT register */
    REG_BIT_CLEAR32(FLEXCAN_CBT(u8HwOffset),(FLEXCAN_CBT_EPROPSEG_MASK_U32 | FLEXCAN_CBT_EPPSEG2_MASK_U32 |
        FLEXCAN_CBT_EPSEG1_MASK_U32 | FLEXCAN_CBT_EPRESDIV_CBT_MASK_U32 | FLEXCAN_CBT_ERJW_MASK_U32));

    temp_cbt = REG_READ32(FLEXCAN_CBT(u8HwOffset));
    temp_cbt |= ((FLEXCAN_CBT_EPROPSEG(timeSeg->Can_PropSeg) | FLEXCAN_CBT_EPSEG2(timeSeg->Can_PhaseSeg2) |FLEXCAN_CBT_EPSEG1(timeSeg->Can_PhaseSeg1) |
                    FLEXCAN_CBT_ERJW(timeSeg->Can_ResyncJumpWidth) |FLEXCAN_CBT_EPRESDIV(timeSeg->Can_Prescaler)));
    REG_WRITE32(FLEXCAN_CBT(u8HwOffset), temp_cbt);
}

static inline void FlexCAN_SetFDTimeSegments(uint8 u8CtrlId, const Can_TimeSegmentType * timeSeg)
{
    uint8 u8HwOffset = 0U;
    uint32 temp_FDCBT = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    REG_BIT_CLEAR32(FLEXCAN_FDCBT(u8HwOffset),FLEXCAN_FDCBT_FPROPSEG_MASK_U32);
    REG_BIT_CLEAR32(FLEXCAN_FDCBT(u8HwOffset),FLEXCAN_FDCBT_FPSEG2_MASK_U32);
    REG_BIT_CLEAR32(FLEXCAN_FDCBT(u8HwOffset),FLEXCAN_FDCBT_FPSEG1_MASK_U32);
    REG_BIT_CLEAR32(FLEXCAN_FDCBT(u8HwOffset),FLEXCAN_FDCBT_FPRESDIV_MASK_U32);
    REG_BIT_CLEAR32(FLEXCAN_FDCBT(u8HwOffset),FLEXCAN_FDCBT_FRJW_MASK_U32);
    temp_FDCBT = REG_READ32(FLEXCAN_FDCBT(u8HwOffset));
    temp_FDCBT |= (FLEXCAN_FDCBT_FPROPSEG(timeSeg->Can_PropSeg) |
                    FLEXCAN_FDCBT_FPSEG2(timeSeg->Can_PhaseSeg2) |
                    FLEXCAN_FDCBT_FPSEG1(timeSeg->Can_PhaseSeg1) |
                    FLEXCAN_FDCBT_FPRESDIV(timeSeg->Can_Prescaler) |
                    FLEXCAN_FDCBT_FRJW(timeSeg->Can_ResyncJumpWidth));
    REG_WRITE32(FLEXCAN_FDCBT(u8HwOffset), temp_FDCBT);
}

/*!
 * @brief Configures FlexCAN time segment parameters for setting up nominal bit rate.
 * @details Sets FlexCAN controller's timing configuration including PROPSEG, PSEG1/2 etc.
 *
 * @param u8CtrlId Controller index (0 ≤ index < CAN_CONTROLLER_COUNT)
 * @param timeSeg Pointer to time segment configuration structure containing:
 *                - propSeg     Propagation segment
 *                - phaseSeg1   Phase buffer segment 1
 *                - phaseSeg2   Phase buffer segment 2
 *                - preDivider  Clock prescaler
 *                - rJumpwidth  Resynchronization jump width
 */
static inline void FlexCAN_SetTimeSegments(uint8 u8CtrlId,const Can_TimeSegmentType * timeSeg)
{
    uint8 u8HwOffset = 0U;
    uint32 temp_ctrl1 = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    REG_BIT_CLEAR32(FLEXCAN_CTRL(u8HwOffset),FLEXCAN_CTRL_PROPSEG_MASK_U8);
    REG_BIT_CLEAR32(FLEXCAN_CTRL(u8HwOffset),FLEXCAN_CTRL_PSEG2_MASK_U8);
    REG_BIT_CLEAR32(FLEXCAN_CTRL(u8HwOffset),FLEXCAN_CTRL_PSEG1_MASK_U8);
    REG_BIT_CLEAR32(FLEXCAN_CTRL(u8HwOffset),FLEXCAN_CTRL_PRESDIV_MASK_U8);
    REG_BIT_CLEAR32(FLEXCAN_CTRL(u8HwOffset),FLEXCAN_CTRL_RJW_MASK_U8);
    temp_ctrl1 = REG_READ32(FLEXCAN_CTRL(u8HwOffset));
    temp_ctrl1 |= ((FLEXCAN_CTRL_PROPSEG(timeSeg->Can_PropSeg) |
                    FLEXCAN_CTRL_PSEG2(timeSeg->Can_PhaseSeg2) |
                    FLEXCAN_CTRL_PSEG1(timeSeg->Can_PhaseSeg1) |
                    FLEXCAN_CTRL_PRESDIV(timeSeg->Can_Prescaler) |
                    FLEXCAN_CTRL_RJW(timeSeg->Can_ResyncJumpWidth)));
    REG_WRITE32(FLEXCAN_CTRL(u8HwOffset), temp_ctrl1);
}

static void Can_FlexCan_Init_Normal_CBT_Baudrate
(
    const uint8 u8HwOffset,
    const uint8 ControllerId,
    const uint8  u8BaudrateIndex
)
{
    /* Local copy of pointer to the controller descriptor. */
    Can_PtrControlerDescriptorType pCanControlerDescriptor = NULL_PTR;
    /* Local copy of pointer to the controller descriptor. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    pCanControlerDescriptor = &(Can_pCurrentConfig->ControlerDescriptors[ControllerId]);

#if (CAN_FD_MODE_ENABLE == STD_ON)
    /* The configuration for Message Buffer Data Size (MBDS)*/
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if ((boolean)(TRUE) == (pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_bFdEnable))
    {
        /* Init CBT register */
        FlexCAN_SetExtendedTimeSegments(ControllerId, &(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_NominalBitRate));
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_RMW32(FLEXCAN_FDCTRL(u8HwOffset), FLEXCAN_FDCTRL_MBDSR_MASK_U32, pCanControlerDescriptor->u32MBBlockSize);
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
        /* Enable FD mode */
#ifdef ERR_IPV_FLEXCAN_0016
    #if (ERR_IPV_FLEXCAN_0016 == STD_ON)
        Can_FlexCan_SetFDENBitErrata(u8HwOffset);
    #endif
#else
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), (uint32)(FLEXCAN_MCR_FDEN_U32));
#endif
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();

        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if ((boolean)TRUE == (pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_bBitRateSwitch))
        {
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_BIT_SET32( FLEXCAN_FDCTRL(u8HwOffset), (uint32)(FLEXCAN_FDCTRL_FDRATE_U32) );
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            FlexCAN_SetFDTimeSegments(ControllerId,&(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_DataBitRate));
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if (((boolean)TRUE!= pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_bTrcvDelayEnable)  && (REG_BIT_GET32( FLEXCAN_CTRL(u8HwOffset), (uint32)(FLEXCAN_CTRL_LPB_U32)) == 0U))
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                FlexCAN_SetTDCOffset(ControllerId,TRUE,pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_u8TrcvDelayCompOffset);
            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                FlexCAN_SetTDCOffset(ControllerId,FALSE,pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_u8TrcvDelayCompOffset);
            }
        }
        else
        {
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_CLEAR32( FLEXCAN_FDCTRL(u8HwOffset), (uint32)(FLEXCAN_FDCTRL_FDRATE_U32));
        }

    #if ( (CAN_CONTROLLER_FD_ISO_CANFD == STD_ON))
        REG_RMW32(FLEXCAN_CTRL2(u8HwOffset), (FLEXCAN_FD_CTRL2_ISOCANFD_EN_U32), ((uint32)(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].u32CanFdCTRL2Register)));
    #endif
    #if ((CAN_CONTROLLER_FD_PREXCEN == STD_ON))
        REG_RMW32(FLEXCAN_CTRL2(u8HwOffset), (FLEXCAN_FD_CTRL2_PREXCEN_U32), ((uint32)(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].u32CanFdCTRL2Register)));
    #endif
    #if(CAN_CONTROLLER_FD_EDFLTDIS == STD_ON)
        REG_RMW32(FLEXCAN_CTRL2(u8HwOffset), (FLEXCAN_FD_CTRL2_EDFLTDIS_U32), ((uint32)(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].u32CanFdCTRL2Register)));
    #endif
    }
    else
    {
#endif /* (CAN_FD_MODE_ENABLE == STD_ON) */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        FlexCAN_SetTimeSegments(ControllerId, &(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_NominalBitRate));
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();
#if (CAN_FD_MODE_ENABLE == STD_ON)
    }
#endif
}


static void Can_FlexCan_Init_Baudrate
(
    const uint8 u8HwOffset,
    const uint8 ControllerId,
    const uint8 u8BaudrateIndex
)
{
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    /* Local copy of pointer to the controller descriptor. */
    const Can_ControlerDescriptorType* pCanControlerDescriptor = &(Can_pControlerDescriptors[ControllerId]);
    const Can_BaudrateConfigType* pFlexcan_Baud_config = &(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex]);
    uint32 u32ValueControlRegister = 0U;

    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u32ValueControlRegister = CanStatic_pControlerDescriptors[ControllerId].pStaticControllerCtrlConfigsPtr->u32ControlRegister;
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    REG_WRITE32( FLEXCAN_CTRL(u8HwOffset), (u32ValueControlRegister & FLEXCAN_CTRL_CONFIG_MASK_U32));
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();

    /* Enable the use of extended bit time definitions */
    FlexCAN_EnableExtCbt(ControllerId, pFlexcan_Baud_config->Can_bFdEnable);

    #if (FLEXCAN_IP_FEATURE_HAS_ENHANCE_CBT == STD_ON)
    if ((pFlexcan_Baud_config->Can_bEnhanceCBTEnable) == (boolean)TRUE)
    {
        /* Enable Enhanced CBT time segments */
        FlexCAN_EnhCbtEnable(ControllerId,TRUE);
        FlexCAN_SetEnhancedNominalTimeSegments(ControllerId, &(pFlexcan_Baud_config->Can_NominalBitRate));
#if (CAN_FD_MODE_ENABLE == STD_ON)
    /* The configuration for Message Buffer Data Size (MBDS)*/
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if ((boolean)(TRUE) == (pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_bFdEnable))
    {
        REG_RMW32(FLEXCAN_FDCTRL(u8HwOffset), FLEXCAN_FDCTRL_MBDSR_MASK_U32, pCanControlerDescriptor->u32MBBlockSize);
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
        /* Enable FD mode */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), (uint32)(FLEXCAN_MCR_FDEN_U32));
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();

        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if ((boolean)TRUE == (pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_bBitRateSwitch))
        {
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_BIT_SET32( FLEXCAN_FDCTRL(u8HwOffset), (uint32)(FLEXCAN_FDCTRL_FDRATE_U32) );
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            FlexCAN_SetEnhancedDataTimeSegments(ControllerId, &(pFlexcan_Baud_config->Can_DataBitRate));
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if (((boolean)TRUE == pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_bTrcvDelayEnable) && (REG_BIT_GET32( FLEXCAN_CTRL(u8HwOffset), (uint32)(FLEXCAN_CTRL_LPB_U32)) == 0U))
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                FlexCAN_SetEnhancedTDCOffset(ControllerId,TRUE,pFlexcan_Baud_config->Can_u8TrcvDelayCompOffset);
            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                FlexCAN_SetEnhancedTDCOffset(ControllerId,FALSE,pFlexcan_Baud_config->Can_u8TrcvDelayCompOffset);
            }
        }
        else
        {
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_CLEAR32( FLEXCAN_FDCTRL(u8HwOffset), (uint32)(FLEXCAN_FDCTRL_FDRATE_U32));
        }

        #if ( (CAN_CONTROLLER_FD_ISO_CANFD == STD_ON))
            REG_RMW32(FLEXCAN_CTRL2(u8HwOffset), (FLEXCAN_FD_CTRL2_ISOCANFD_EN_U32), ((uint32)(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].u32CanFdCTRL2Register)));
        #endif
        #if ((CAN_CONTROLLER_FD_PREXCEN == STD_ON))
            REG_RMW32(FLEXCAN_CTRL2(u8HwOffset), (FLEXCAN_FD_CTRL2_PREXCEN_U32), ((uint32)(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].u32CanFdCTRL2Register)));
        #endif
        #if(CAN_CONTROLLER_FD_EDFLTDIS == STD_ON)
            REG_RMW32(FLEXCAN_CTRL2(u8HwOffset), (FLEXCAN_FD_CTRL2_EDFLTDIS_U32), ((uint32)(pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].u32CanFdCTRL2Register)));
        #endif
    }
#endif
    }
    else
    #endif    /* End of (FLEXCAN_IP_FEATURE_HAS_ENHANCE_CBT == STD_ON)  */
    {
        #if (FLEXCAN_IP_FEATURE_HAS_ENHANCE_CBT == STD_ON)
        /* Disable Enhanced CBT time segments */
        FlexCAN_EnhCbtEnable(ControllerId,FALSE);
        #endif
        Can_FlexCan_Init_Normal_CBT_Baudrate(u8HwOffset, ControllerId, u8BaudrateIndex);
    }

}


/*=================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/*================================================================================================*/

/**
* @brief          Initialisation of indicator, statuses, etc.
* @details        Initialisation of indicator, statuses, etc.
*                 This routine is called by:
*                 - Can_Init() from Can.c file.
*
* @pre            At least one controller must be configured in the Driver structure.
* @post           Set variables into a definite state.
*
*
*/
void Can_FlexCan_InitVariables( void )
{
    /* Index CAN controllers from configuration. */
    uint8 u8CtrlIndex = 0U;

    uint8 u8MbIndex = 0U;
    uint16 u16MBGlobalIndex = 0U;

    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType pCanMbConfigContainer = NULL_PTR;

    pCanMbConfigContainer = &(Can_pCurrentConfig->MBConfigContainer);

#if (CAN_TIMEOUT_AS_LOOP == STD_ON)
    Can_u32TicksDelayDuration = (uint32)CAN_TIMEOUT_DURATION; //Can_u32TicksDelayDuration uint is counter
#else
    Can_u32TicksDelayDuration = (uint32)CAN_TIMEOUT_DURATION;  // Can_u32TicksDelayDuration uint is us
#endif
    /* Init all global varibales/statuses for all controllers. */
    for ( u8CtrlIndex = 0U; u8CtrlIndex < (uint8)CanStatic_pCurrentConfig->u8ControllersConfigured; u8CtrlIndex++)
    {
        /* Init INT Disable nesting indicator. It is incremented after every call of Can_DisableControllerInterrupts().
           The function Can_EnableControllerInterrupts() shall perform no action when Can_DisableControllerInterrupts() has not been called before. */
        Can_ControllerStatuses[u8CtrlIndex].s8IntDisableLevel = (sint8)0;
        /* Set to null the first Tx MB index for every controller. */
        Can_ControllerStatuses[u8CtrlIndex].u8FirstTxMBIndex = (uint8)0U;

        /* Set  interrupt mode status to interrupt enabled mode.
           This is needed in order to support the implementation of requirements CAN425 and CAN426 into Can_SetControllerMode API. */
        Can_ControllerStatuses[u8CtrlIndex].eInterruptMode= CAN_INTERRUPT_ENABLED;

        /* Set the controller state to STOP after power-up */
        Can_ControllerStatuses[u8CtrlIndex].ControllerState = CAN_CS_STOPPED;

        /* Set the controller current baudrate index as default */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        Can_ControllerStatuses[u8CtrlIndex].u8CurrentBaudRateIndex = (uint8)(Can_pControlerDescriptors[u8CtrlIndex].u8DefaultBaudRateIndex);

#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
        Can_ControllerStatuses[u8CtrlIndex].eCanIcomState = CAN_ICOM_DEACTIVATED;
#endif /* (CAN_PUBLIC_ICOM_SUPPORT == STD_ON) */
    }
    /* Map tu16MBGlobalIndex (the index of HOH in the HOW array) into the u16MBMapping array*/
    for ( u16MBGlobalIndex = 0U; u16MBGlobalIndex < pCanMbConfigContainer->uMessageBufferConfigCount; u16MBGlobalIndex++)
    {
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u8MbIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u8CtrlIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8ControllerId;
        Can_ControllerStatuses[u8CtrlIndex].u16MBMapping[u8MbIndex] = u16MBGlobalIndex;
    }
}

#ifdef CAN_SET_BAUDRATE_API
#if (CAN_SET_BAUDRATE_API == STD_ON)
/*================================================================================================*/
/**
* @brief          Service for set baudrate of CAN controller.
* @details        Set baudrate of CAN controller.
*                 This routine is called by:
*                  - Can_SetBaudrate() from Can.c file.
*
* @param[in]      Controller CAN controller for which the set baudrate shall be done. Based on configuration order list (CanControllerId).
*
* @pre            At least one controller must be configured in the Driver structure.
*
*/
void Can_FlexCan_SetBaudrate(uint8 Controller)
{
    /* Controller hardware offset on chip. */
    uint8         u8HwOffset = 0U;
    /* Variable to hold the index of the current baudrate */
    uint8          u8BaudrateIndex = 0U;

    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[Controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    /* Get the index of the current baudrate */
    u8BaudrateIndex = Can_ControllerStatuses[Controller].u8CurrentBaudRateIndex;

    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_14();
    /* Clear CAN_MCR[MDIS] to enable Can module. */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MDIS_U32);
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_14();

    Can_FlexCan_Init_Baudrate(u8HwOffset, Controller, u8BaudrateIndex);

    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_14();
    /* Set CAN_MCR[MDIS] to disable Can module. */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MDIS_U32);
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_14();
}

#endif
#endif

/*================================================================================================*/
/**
* @brief          Service for (re)initializing only CAN controller specific settings.
* @details        CAN controller (re-)initialization.
*                 This routine is called by:
*                  - Can_Init() from Can.c file.
*                  - Can_ChangeBaudrate() from Can.c file.
*
* @param[in]      Controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
*
* @pre            At least one controller must be configured in the Driver structure.
* @post           Set the MBs and interrupts into predefinite state for Can bus communication.
*
*
*/
Std_ReturnType Can_FlexCan_InitController(uint8 Controller)
{
    /* Local copy of pointer to the controller descriptor. */
    Can_PtrControlerDescriptorType pCanControlerDescriptor = NULL_PTR;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Variable for return status. */
    Std_ReturnType eResetReturn = (Std_ReturnType)E_OK;
    /* Variable to hold the index of the current baudrate */
    uint8 u8BaudrateIndex = 0U;
    uint8 u8RegCount = 0U;
    uint32 u32ValueControlRegister = 0U;
    /* Max number of mb */
    uint8 u8MbMax = 0U;
    uint32 u32TempAddr;
    uint32 u32TempAddrMax;
    /* Timeout counter. */
    uint32 u32TotalElapsedTime = 0U;

    /* Fill the local pointer copy with address of the Controller Descriptor.  */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    pCanControlerDescriptor = &(Can_pCurrentConfig->ControlerDescriptors[Controller]);

    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[Controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return E_NOT_OK;
    }
    #endif
    /* Get the index of the current baudrate */
    u8BaudrateIndex = Can_ControllerStatuses[Controller].u8CurrentBaudRateIndex;

    /* Go to Freeze mode to be able to enter Module Disable mode */
    eResetReturn = Can_FlexCan_GotoFreezeMode(u8HwOffset);

    if ((Std_ReturnType)E_OK == eResetReturn)
    {
        /* Reset Controller*/
        eResetReturn = Can_FlexCan_ResetController( u8HwOffset);
    }
#ifdef CAN_FLEXCAN_CLKSRC_AVAILABLE
    if ((Std_ReturnType)E_OK == eResetReturn)
    {
        /* Selects the clock source to the CAN Protocol Engine (PE) to be either the peripheral clock or the oscillator clock */
        eResetReturn = Can_FlexCan_SellectClockSource(Controller, u8HwOffset, u8BaudrateIndex);
    }
#endif /* CAN_FLEXCAN_CLKSRC_AVAILABLE */

    if ((Std_ReturnType)E_OK == eResetReturn)
    {
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_SRXDIS_U32);// PRQA S 2842

        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();

        Can_FlexCan_Init_Baudrate(u8HwOffset, Controller, u8BaudrateIndex);

        /* Update the value of the CTRL2[TASD]] bit field */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_RMW32(FLEXCAN_CTRL2(u8HwOffset), FLEXCAN_CTRL2_TASD_U32, (uint32)(((uint32)pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].u8TxArbitrationStartDelay)) << FLEXCAN_CTRL2_TASD_SHIFT_U8);// PRQA S 2842

    #ifdef ERR_IPV_FLEXCAN_0015
    #if(ERR_IPV_FLEXCAN_0015==STD_ON)
        /* If RFIFO is enabled then the first MBs will be used by the FIFO, initialize the
        u32CancelMBIndex to the value of Max. MB supported to avoid the false TX-MB cancellation */
        if ( CAN_CONTROLLERCONFIG_RXFIFO_U32 == (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_RXFIFO_U32))
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            Can_ControllerStatuses[Controller].u32CancelMBIndex = CanStatic_pControlerDescriptors[Controller].u8NumberOfMB;
        }
        else /* RxFIFO is disabled */
        {
            /* Init the Cancelled MB index with a precalculated value - out of range for every controller. */
            Can_ControllerStatuses[Controller].u32CancelMBIndex = (Can_HwHandleType)CAN_MAXMB_SUPPORTED;
        }
    #else
        #error : the define ERR_IPV_FLEXCAN_0015 must not be STD_OFF
    #endif
#else
        /* Init the Cancelled MB index with a precalculated value - out of range for every controller. */
        Can_ControllerStatuses[Controller].u32CancelMBIndex = (Can_HwHandleType)CAN_MAXMB_SUPPORTED;
#endif
        /* Clear Tx guard flags. */
        u8RegCount = 0U;
        do
        {
            Can_ControllerStatuses[Controller].bTxGuard[u8RegCount] = (boolean)FALSE;
            u8RegCount++;
        }
        while(u8RegCount < (uint8)CAN_MAXMB_SUPPORTED);

#ifdef ERR_IPV_FLEXCAN_0015
    #if(ERR_IPV_FLEXCAN_0015==STD_ON)
        u8RegCount = 0U;
        do
        {
        #if (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_64_U8)
            Can_ControllerStatuses[Controller].u32TxCancelFlag[u8RegCount] = (PduIdType)0x0UL;
        #else
            Can_ControllerStatuses[Controller].u32TxCancelFlag[u8RegCount] = (uint32)0x0UL;
        #endif
        u8RegCount++;
        }
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        while(u8RegCount < (uint8)((uint8)CanStatic_pControlerDescriptors[Controller].u8NumberOfMB >> FLEXCAN_MB_SHIFT5BIT_U8));
    #else
        #error : the define ERR_IPV_FLEXCAN_0015 must not be STD_OFF
    #endif
#endif

#if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
        /* Check if BCC support is enabled in configuration ,IRMQ =0, ENABLE GLOBAL MASK,IRMQ =1, ENABLE INDIVIAL MASK*/
        if ( CAN_CONTROLLERCONFIG_BCC_EN_U32 != (CanStatic_pControlerDescriptors[Controller].u32Options & CAN_CONTROLLERCONFIG_BCC_EN_U32) )
        {
#endif /* (CAN_BCC_SUPPORT_ENABLE == STD_ON) */
            SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
            /* Enable individual MB filter masking. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_BCC_U32);// PRQA S 2842
            SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();
#if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
        }
#endif /* (CAN_BCC_SUPPORT_ENABLE == STD_ON) */
        /* Loop Back Mode configuration. Clear also the MCR[SRCXDIS] to allow receiving frames transmitted by itself. */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        u32ValueControlRegister = CanStatic_pControlerDescriptors[Controller].pStaticControllerCtrlConfigsPtr->u32ControlRegister;
        if ( FLEXCAN_CTRL_LPB_U32 == (u32ValueControlRegister & FLEXCAN_CTRL_LPB_U32) )
        {
            SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_SRXDIS_U32);// PRQA S 2842

            SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();
        }
        u32TempAddr = CAN_GET_BASE_ADDRESS(u8HwOffset) + FLEXCAN_MB_OFFSET_U32;// PRQA S 2842

        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        u32TempAddrMax = u32TempAddr + (uint32)((uint32)(CanStatic_pControlerDescriptors[Controller].u8NumberOfMB) * (uint32)16U);

        while(u32TempAddr < u32TempAddrMax)
        {
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32( u32TempAddr, (uint32)0U);
            u32TempAddr = u32TempAddr + 4U;
        }
        /* Stage1: init RxFifo ******************************************************************** */

#if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
if(CanStatic_pControlerDescriptors[Controller].is_rx_fifo_needed != 0U)
{
    Can_FlexCan_InitRxFiFo(Controller, u8HwOffset);
}
#endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */

#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
if(CanStatic_pControlerDescriptors[Controller].is_enhanced_rx_fifo_needed != 0U)
{
    Can_FlexCan_InitERFiFo(Controller, u8HwOffset);
}
#endif /* (CAN_ENHANCE_FIFO_ENABLE == STD_ON) */

        /* Stage2: Init Rx and Tx MBs ******************************************************************** */
        Can_FlexCan_InitReceiveMBs ( Controller, u8HwOffset);

        Can_FlexCan_InitTransmitMBs(Controller, u8HwOffset);

        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if(Can_pControlerDescriptors[Controller].u8MaxMBCount > 0U)
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u8MbMax = Can_pControlerDescriptors[Controller].u8MaxMBCount - 1U;
        }
        else
        {
            u8MbMax = 0U;
        }
        /* Set the number of MBs configured for this controller (Rx + Tx MBs). */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_RMW32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MAXMB_U32, ((uint32)u8MbMax)) ;// PRQA S 2842
#ifdef CAN_ENABLE_USER_MODE_SUPPORT
    #if (STD_ON == CAN_ENABLE_USER_MODE_SUPPORT)
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_SUPV_U32);
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();
    #endif
#endif

#ifdef ERR_IPV_FLEXCAN_0015
      #if(ERR_IPV_FLEXCAN_0015==STD_ON)
    /* Do not set the Abort Enable bit of the MCR */
      #else
        #error : the define ERR_IPV_FLEXCAN_0015 must not be STD_OFF
      #endif
#else
    #if (CAN_HW_TRANSMIT_CANCELLATION == STD_ON)
            /* Abort Enable: Tx Cancelation supported and used for this Controller. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_AEN_U32);
    #endif /* (ERR_IPV_0015==STD_ON) */
#endif

        /* Pre-calculated MB INT masks (used in Can_EnableControllerInterrupts) - If events are set for polling mode these bits are not set.
            Clear all INTs flags  .. for MBs (w1c bits). */
        u8RegCount=0U;
        do
        {
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32( Can_IflagImask[u8RegCount][u8HwOffset].u32CanIflag, (uint32)(FLEXCAN_32BITMASK_U32) );// PRQA S 2843
            u8RegCount++;
        }
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        while(u8RegCount < (uint8)(CanStatic_pControlerDescriptors[Controller].u8NumberOfMB >> FLEXCAN_MB_SHIFT5BIT_U8));

        /* Clear bits for Tx/Rx/BusOff/Err/(w1c bits). */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_WRITE32( FLEXCAN_ESR(u8HwOffset), (uint32)(((uint32)(FLEXCAN_ESR_BOFFINT_U32 | FLEXCAN_ESR_ERRINT_U32 | FLEXCAN_ESR_WAK_INT_U32)) & FLEXCAN_ESR_CONFIG_MASK_U32));// PRQA S 2842
#if (CAN_FD_MODE_ENABLE == STD_ON)
        if ((((uint32)1U << u8HwOffset) & CAN_FD_CONTROLLER_SUPPORTED) != 0U)
        {
            /* clear flag FAST error interrupt */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            REG_WRITE32( FLEXCAN_ESR(u8HwOffset), (FLEXCAN_ESR_ERRINT_FAST_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
        }
#endif
        /* Clear the Error Counters Register. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_WRITE32( FLEXCAN_ECR(u8HwOffset), (uint32)(((uint32)0UL) & FLEXCAN_ECR_CONFIG_MASK_U32));// PRQA S 2842


        /* Release the internal lock. Reading the Free Running Timer is not mandatory. If not executed the MB remains locked,
            unless the CPU reads the C/S word of another MB.*/
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_READ32( FLEXCAN_TIMER(u8HwOffset));// PRQA S 2842

        /* Disable module to configure clock source (if it is supported)*/
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_05();
         /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
         /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_MDIS_U32);// PRQA S 2842

        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_05();
        /* Load local time-out variable with configured time-out value*/
        u32TotalElapsedTime = 0U;

        /* After controller disable, wait until low power mode acknowledgement bit to set*/
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        // PRQA S 2842 ++
        while ( (FLEXCAN_MCR_LPMACK_U32 != ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_LPMACK_U32)) && \
                (u32TotalElapsedTime < Can_u32TicksDelayDuration) \
              )
        {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
        }
        // PRQA S 2842 --
        if (u32TotalElapsedTime >= Can_u32TicksDelayDuration)
        {
            eResetReturn = (Std_ReturnType)E_NOT_OK;
        }
        else
        {
            Can_ControllerStatuses[Controller].ControllerState = CAN_CS_STOPPED;
        }
    } /* (eResetReturn == E_OK) */

    return eResetReturn;
}


/*================================================================================================*/
/**
* @brief          Service for de-initializing only CAN controller specific settings.
* @details        CAN controller de-initialization.
*                 This routine is called by:
*                  - Can_DeInit() from Can.c file.
*
* @param[in]      Controller: CAN controller for which the initialization shall be done. Based on configuration order list (CanControllerId).
*
* @pre            At least one controller must be configured in the Driver structure.
* @post           De-initialization controller configuration.
*
*
*/
void Can_FlexCan_DeInitController( uint8 Controller)
{
    /* Controller hardware offset on chip. */
    uint8           u8HwOffset = 0U;
    /* Variable for return status. */
    Std_ReturnType  eReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Get the hardware offset of controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[Controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    /* Reset Controller*/
    eReturnValue = Can_FlexCan_ResetController( u8HwOffset);
    if((Std_ReturnType)E_OK == eReturnValue)
    {
        /* Set Controller state UNINIT */
        Can_ControllerStatuses[Controller].ControllerState = CAN_CS_UNINIT;
    }
}

/*================================================================================================*/
/**
* @brief          Service obtains the error state of the CAN controller.
* @details        Service obtains the error state of the CAN controller.
*                 This routine is called by:
*                  - Can_GetControllerErrorState() from Can.c file.
*
* @param[in]      Controller: CAN controller for which the initialization shall be done. Based on configuration order list (CanControllerId).
*
* @pre            At least one controller must be configured in the Driver structure.
* @post           Return the error state of Controller
*
*
*/
Can_ErrorStateType Can_FlexCan_GetControllerErrorState( uint8 Controller)
{
    /* Controller hardware offset on chip. */
    uint8   u8HwOffset = 0U;
    /* The value Error State of Controller */
    uint32  u32ErrorState = 0U;
    /* Update Error State of Controller */
    Can_ErrorStateType  eCtrlErrState = CAN_ERRORSTATE_BUSOFF;

    /* Get the hardware offset of controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[Controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eCtrlErrState;
    }
    #endif
    /* Get the value from FLTCONF field */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    u32ErrorState = REG_READ32(FLEXCAN_ESR(u8HwOffset)) & FLEXCAN_ESR_FLTCONF_U32;

    switch(u32ErrorState)
    {
        case (FLEXCAN_ESR_FLTCONF_ERROR_ACTIVE_U32):
        {
            eCtrlErrState = CAN_ERRORSTATE_ACTIVE;
            break;
        }
        case (FLEXCAN_ESR_FLTCONF_ERROR_PASSIVE_U32):
        {
            eCtrlErrState = CAN_ERRORSTATE_PASSIVE;
            break;
        }
        default:
            /* Nothing to do. */
            break;
    }
    return eCtrlErrState;
}

/*================================================================================================*/
/**
* @brief          Service to Perform software triggered state transitions of the CAN controller State machine.
* @details        Transition controller to another state/mode.
*                 This routine is called by:
*                  - Can_SetControllerMode() from Can.c file.
*                  - Can_IPW_ProcessBusOff() from Can_IPW.c file.
*
* @param[in]      Controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      pCanControlerDescriptor Pointer to controller descriptor configuration
* @param[in]      Transition Possible transitions
*
* @return         Std_ReturnType
* @retval         E_OK transition initiated
* @retval         E_NOT_OK development or production error
*
* @pre            Controller is configured and must be into a state that permit the valid transition to another different state.
* @post           Shall enable interrupts that are needed in the new state. Shall disable interrupts that are not allowed in the new state.
*
* @requirements   CAN283
*
*/
Std_ReturnType Can_FlexCan_SetControllerMode( uint8 Controller,
                                            const Can_ControlerDescriptorType* pCanControlerDescriptor,
                                            Can_ControllerStateType Transition,
                                            boolean canif_notification_required)
{

    /* Variable for return status. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;

    /*
    (CAN017) The function Can_SetControllerMode shall perform software triggered state transitions of the CAN controller State machine.
    */
    switch (Transition)
    {
        /* CANIF_CS_STARTED -> CANIF_CS_STOPPED. */
        /*
        (CAN283) The function Can_SetControllerMode(CAN_CS_STOPPED) shall not call a cancellation notification.
        */
        case (CAN_CS_STOPPED):
            eReturnValue = Can_FlexCan_SetControllerToStopMode(Controller, pCanControlerDescriptor, canif_notification_required);
            break;

        /* CANIF_CS_STOPPED -> CANIF_CS_STARTED. */
        case (CAN_CS_STARTED):
            eReturnValue = Can_FlexCan_SetControllerToStartMode(Controller, pCanControlerDescriptor);
            break;

        /* CANIF_CS_STOPPED -> CANIF_CS_SLEEP. */
        case (CAN_CS_SLEEP):
            eReturnValue = Can_FlexCan_SetControllerToSleepMode(Controller);
            break;
            /* Unknown transition requested. */
            default:
                /*
                (CAN200) If development error detection for the Can module is enabled: if an invalid transition has been requested, the function Can_SetControllerMode shall raise the error CAN_E_TRANSITION and return E_NOT_OK.
                */
#if (CAN_DEV_ERROR_DETECT == STD_ON)

        (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_SET_CONTROLLER_MODE, (uint8)CAN_E_TRANSITION);
#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */
                break;

        } /* end switch */

    return (eReturnValue);
}


/*================================================================================================*/
/**
* @brief          Service disables all interrupts for the given CAN controller.
* @details        This routine is called by:
*                 - Can_DisableControllerInterrupts() from Can.c file.
*
* @param[in]      Controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      pCanControlerDescriptor Pointer to controller descriptor configuration
*
* @pre            Disable interrupts must be called prior to enable interrupts.
* @post           Clear all flags/bits that are needed for disabling the interrupts.
*
*
*/
void Can_FlexCan_DisableControllerInterrupts( uint8 Controller)
{

    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_00();
    /*
    (CAN202) When Can_DisableControllerInterrupts has been called several times, Can_EnableControllerInterrupts must be called
                as many times before the interrupts are re-enabled.
    */
    Can_ControllerStatuses[Controller].s8IntDisableLevel++;

    /* If nesting level is zero or below zero; <0 needed for reentrancy. */
    /*
    (CAN049) The function Can_DisableControllerInterrupts shall disable all interrupts for this CAN controller only at the first call of this function.
    */
    if ( (sint8)1 == Can_ControllerStatuses[Controller].s8IntDisableLevel )
    {
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_00();
        /* Switch to disabled mode. */
        Can_ControllerStatuses[Controller].eInterruptMode = CAN_INTERRUPT_DISABLED;
        Can_FlexCan_DisableInterrupts(Controller);
    }
    else
    {
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_00();
    }
}


/*================================================================================================*/
/**
* @brief          Service enables all interrupts that shall be enabled according the current software status.
* @details        This routine is called by:
*                  - Can_EnableControllerInterrupts() from Can.c file.
*
* @param[in]      Controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      pCanControlerDescriptor Pointer to controller descriptor configuration
*
* @pre            Can be executed only if disable interrupts was called before.
* @post           Enable all interrupts that must be enabled according the current sw status.
*
*
*/
void Can_FlexCan_EnableControllerInterrupts(uint8 Controller,
                                            const Can_ControlerDescriptorType* pCanControlerDescriptor )
{
    /* Variable that tells if disable ints was called at least once before. */
    uint8 u8DisCalledBefore = 0U;
    /*
    (CAN202) When Can_DisableControllerInterrupts has been called several times, Can_EnableControllerInterrupts must be called as many
    times before the interrupts are re-enabled.
    */
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_01();

    if ( Can_ControllerStatuses[Controller].s8IntDisableLevel > (sint8)0 )
    {
        /* When s8IntDisableLevel is greater than 0  means Can_DisableControllerInterrupts was called at least once before this call of current function. */

        /* Decrement the nesting level. */
        Can_ControllerStatuses[Controller].s8IntDisableLevel--;

        u8DisCalledBefore = (uint8)0x1U;
    }

    /* Can_DisableControllerInterrupts and Can_EnableControllerInterrupts do not modify the software flags. */

    /*
    (CAN208) The function Can_EnableControllerInterrupts shall perform no action when Can_DisableControllerInterrupts has not been called before.
    */
    if ( ((sint8)0 == Can_ControllerStatuses[Controller].s8IntDisableLevel) && ((uint8)0x1U == u8DisCalledBefore) )
    {
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_01();
        /* Switch to enabled mode. */
        Can_ControllerStatuses[Controller].eInterruptMode = CAN_INTERRUPT_ENABLED;
        Can_FlexCan_EnableInterrupts(Controller, pCanControlerDescriptor);
    }
    else
    {
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_01();
    }
}


/*================================================================================================*/
/**
* @brief          Local function for canceling low priority msg during Can Write operation.
* @details        This routine is called by:
*                  - Can_FlexCan_Write() from Can_FlexCan.c file.
*                  - Can_AbortMb() from Can.c file.
*
* @param[in]      controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      mbindex index of the message buffer to be canceled
*
* @pre            A Tx message with a higher priority was requested for a MB.
* @post           Inform CanIf about cancellation in case of success.
*
*
*/
#if (CAN_API_ENABLE_ABORT_MB == STD_ON)

/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
void Can_FlexCan_Cancel(uint8 controller, uint16 u16MBGlobalIndex)
{
    uint8 u8MbIndex = 0U;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Some temporary variables for registers read/write.  */
    /* Configuration register for current MB. */
    uint32 u32MbConfig = 0U;

    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8MbIndex = ((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;
    /* Tell the interrupt routine that cancellation of this MB is in progress. */
    Can_ControllerStatuses[controller].u32CancelMBIndex = (Can_HwHandleType)u8MbIndex;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used*/
    u8HwOffset = CanStatic_pControlerDescriptors[controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eCtrlErrState;
    }
    #endif
    /* Check if the MB is still full. */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if ( (uint32)(REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex))) & (uint32)(FLEXCAN_MBCS_CODE_U32)) == (uint32)(FLEXCAN_MBCS_CODETX_U32 | FLEXCAN_MBCS_CODETXEN_U32) )
    {

  #ifdef ERR_IPV_FLEXCAN_0015
    #if(ERR_IPV_FLEXCAN_0015==STD_ON)
        /* MB still full -> deactivate it. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4,pointer arithmetic other than array indexing used */
        u32MbConfig = ( REG_READ32( FLEXCAN_MB((u8HwOffset), (u16MBGlobalIndex))) & (uint32)(~FLEXCAN_MBCS_CODE_U32)) | FLEXCAN_MBCS_CODETX_U32;
        #if (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_64_U8)
            Can_ControllerStatuses[controller].u32TxCancelFlag[(u8MbIndex >> FLEXCAN_MB_SHIFT5BIT_U8)] |= (PduIdType)(((uint32)0x01U) << ((uint32)u8MbIndex));
        #else
            Can_ControllerStatuses[controller].u32TxCancelFlag[(u8MbIndex >> FLEXCAN_MB_SHIFT5BIT_U8)] |= ((uint32)0x01U) << ((uint32)u8MbIndex);
        #endif
     #else
        #error : the define ERR_IPV_FLEXCAN_0015 must not be STD_OFF
     #endif
  #else
        /* MB still full -> cancel it. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32MbConfig = ( REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex))) & (uint32)(~FLEXCAN_MBCS_CODE_U32)) | FLEXCAN_MBCS_CODETX_U32 | FLEXCAN_MBCS_CODETXABORT_U32;
#endif
        /* Send command to abort the message */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        REG_WRITE32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex)), (uint32)(u32MbConfig));
    }
}
#endif /* (CAN_API_ENABLE_ABORT_MB == STD_ON) */
/*================================================================================================*/
/**
* @brief          Process a message buffer abort
* @details        This function write a abort code (b'1001) to MBCS[CODE] field of the MB.
*                This routine is called by:
*                - CanIf or an upper layer according to Autosar requirements.
*
* @param[in]      Hth - HW-transmit handler
*
* @pre            Driver must be initialized and the current MB transmission should be ready for transmit.
*
*
*/
#if ((CAN_API_ENABLE_ABORT_MB == STD_ON))

void Can_FlexCan_AbortMb( Can_HwHandleType Hth )
{
    uint8 u8Controller;
    /* Variable for indexing all the MBs fron hardware unit chain (all controllers). */
    uint16 u16MBGlobalIndex = 0U;
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType pCanMbConfigContainer = NULL_PTR;

    pCanMbConfigContainer = &(Can_pCurrentConfig->MBConfigContainer);

    u16MBGlobalIndex = Hth;
#if (CAN_MULTIPLEXED_TRANSMISSION == STD_ON)
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    while ( (u16MBGlobalIndex < pCanMbConfigContainer->uMessageBufferConfigCount) && \
            (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u32HWObjID != Hth) \
          )
    {
        u16MBGlobalIndex++;
    }
#endif
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8Controller = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8ControllerId;

#if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* Controller ID must be within range and the selected Controller must be configured for use in the config tool. */
     /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if (CAN_NULL_OFFSET == (CanStatic_pControlerDescriptors[u8Controller].u8ControllerOffset))
    {
        (void)Det_ReportError( (uint16)CAN_MODULE_ID, (uint8)CAN_INSTANCE, (uint8)CAN_SID_ABORT_MB, (uint8)CAN_E_PARAM_CONTROLLER);
    }
    else
    {
#endif
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
#if ((CAN_ABORT_ONLY_ONE_MB==STD_OFF) && (CAN_MULTIPLEXED_TRANSMISSION==STD_ON))
        do
        {
            Can_FlexCan_Cancel(u8Controller, u16MBGlobalIndex);
            u16MBGlobalIndex++;
        }
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
       while ( (u16MBGlobalIndex < pCanMbConfigContainer->uMessageBufferConfigCount) && \
                (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u32HWObjID == Hth) \
            );
#else /* CAN_ABORT_ONLY_ONE_MB==STD_OFF */
        Can_FlexCan_Cancel( u8Controller, u16MBGlobalIndex);
#endif   /* CAN_ABORT_ONLY_ONE_MB==STD_ON */

#if (CAN_DEV_ERROR_DETECT == STD_ON)
    }
#endif
}
#endif /* (CAN_API_ENABLE_ABORT_MB == STD_ON) */
/*================================================================================================*/
/**
* @brief          Can_FlexCan_Write checks if hardware transmit object that is identified by the HTH is free.
* @details        Can_FlexCan_Write checks if hardware transmit object that is identified by the HTH is free.
*                     Can_Write checks if another Can_Write is ongoing for the same HTH.
*                     a) hardware transmit object is free:
*                         The mutex for that HTH is set to 'signaled' the ID, DLC and SDU are put in a format appropriate for
*                           the hardware (if necessary) and copied in the appropriate hardware registers/buffers.
*                         All necessary control operations to initiate the transmit are done.
*                         The mutex for that HTH is released. The function returns with E_OK.
*                     b) hardware transmit object is busy with another transmit request.
*                         The function returns with CAN_BUSY.
*                     c) A preemptive call of Can_Write has been issued, that could not be handled reentrant (i.e. a call with the same HTH).
*                         The function returns with CAN_BUSY the function is non blocking
*                     d) The hardware transmit object is busy with another transmit request for an L-PDU that has lower priority than that for the current request
*                         The transmission of the previous L-PDU is cancelled (asynchronously).
*                         The function returns with CAN_BUSY.
*                         This routine is called by:
*                         - Can_Write() from Can.c file.
*                     Algorithm Description:
*                     Case1: TxMUX supported = ON
*                           Can_Write receive the Hth handle and the PduInfo for transmission. It starts to check from the first MBs of the
*                           current controller to search for a free MB. On the first free MB it stops and place the PduInfo and activate the transmission.
*                           In this case function set E_OK for return value and all other functionality is skipped.
*                           If no MB is finded as free then the lowest priority MB is selected for comparing with the priority of the current PduInfo.
*                           If the current PduInfo has a higher priority than the current lower priority (from all MBs) then this lower priority MB is canceled.
*                    Case2: TxMUX supported = OFF
*                          CanWrite() receive the Hth handle and the PduInfo for transmission. It checks if MB with the same index as Hth is free and if yes prepare
*                          and sends the current PduInfo data. If that MB is bussy with another data then it checks the priority between these 2 structures.
*                          Depending by the last evaluation it decides what MB data to cancel.
*
* @param[in]      Hth information which HW-transmit handle shall be used for transmit.
*                 Implicitly this is also the information about the controller to use
*                 because the Hth numbers are unique inside one hardware unit.
* @param[in]      PduInfo Pointer to SDU user memory, DLC and Identifier
*
* @return          Std_ReturnType
* @retval          E_OK write command has been accepted
* @retval          E_NOT_OK development error occured
* @retval          CAN_BUSY no TX hardware buffer available or preemtive call of Can_Write() that can't be implemented reentrant
*
* @pre            The MB must be configured for Tx.
* @post           Transmit the data or ignore it in case of MB is full with another task.
*
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
Flexcan_Ip_StatusType Can_FlexCan_Write( Can_HwHandleType Hth,
                                                   const Can_PduType* PduInfo )
{
    /* Variable for return status. */
    Flexcan_Ip_StatusType eReturnValue = FLEXCAN_STATUS_BUSY;
    /* Variable for keeping the controller Id. */
    uint8 u8CtrlId = 0U;
    /* Variable for indexing the MBs. */
    uint8 u8MbIndex = 0U;
    /* General purpose variable */
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    uint16 u16MBGlobalIndex = 0U;
    /* Pointer to the MB container structure. */
    Can_PtrMBConfigContainerType pCanMbConfigContainer = NULL_PTR;

#if (CAN_FD_MODE_ENABLE == STD_ON)
    /*variable for current baudrate index*/
    uint8 u8BaudrateIndex = 0U;
    const Can_ControlerDescriptorType* pCanControlerDescriptor;
    boolean bEnabledFD;
#endif
    pCanMbConfigContainer   = &(Can_pCurrentConfig->MBConfigContainer);

    u16MBGlobalIndex = Hth;
#if (CAN_MULTIPLEXED_TRANSMISSION == STD_ON)
    /* Calculate the MB index. When transmit multiplex is enabled search any MB to be free, MBs that have the same ObjectID
    When Multiplex is disabled ,you can have more than one controller, everyone having MBs configured. In this case the index of the MB is different from the
            one in the plugin */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    while ( (u16MBGlobalIndex < pCanMbConfigContainer->uMessageBufferConfigCount) && \
            (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u32HWObjID != Hth) \
          )
    {
        u16MBGlobalIndex++;
    }
#endif
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8CtrlId = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8ControllerId;

#if (CAN_FD_MODE_ENABLE == STD_ON)
     /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    pCanControlerDescriptor = &(Can_pCurrentConfig->ControlerDescriptors[u8CtrlId]);
    /* Get the index of the current baudrate */
    u8BaudrateIndex = Can_ControllerStatuses[u8CtrlId].u8CurrentBaudRateIndex;
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if (((boolean)TRUE == (pCanControlerDescriptor->pBaudrateConfigsPtr[u8BaudrateIndex].Can_bFdEnable)))
    {
        bEnabledFD = (boolean)TRUE;
    }
    else
    {
        bEnabledFD = (boolean)FALSE;
    }
#endif
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return FLEXCAN_STATUS_ERROR;
    }
    #endif
#if (CAN_DEV_ERROR_DETECT == STD_ON)

#if (CAN_FD_MODE_ENABLE == STD_ON)
    eReturnValue = Can_FlexCan_ValidHth( PduInfo, u16MBGlobalIndex, bEnabledFD);
#else
    eReturnValue = Can_FlexCan_ValidHth( PduInfo, u16MBGlobalIndex, (boolean)FALSE);
#endif /* (CAN_FD_MODE_ENABLE == STD_ON)   */
    if ((Std_ReturnType)E_OK == eReturnValue)
    {

#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */

    #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
        /* [SWS_CAN_00470] If Pretended  Networking  is  activated  CanDrv  shall  reject Can_Write() requests with return value CAN_BUSY. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        if( CAN_ICOM_ACTIVATED == Can_ControllerStatuses[u8CtrlId].eCanIcomState)
        {
            eReturnValue = (Std_ReturnType)E_NOT_OK;
        }
        if ((Std_ReturnType)E_NOT_OK != eReturnValue)
        {
    #endif

    #if (CAN_MULTIPLEXED_TRANSMISSION == STD_ON)
        /* Need to find a free MB for transmission. This do-while block is executed only when multiplex transmission is ON because the data can be stored in any MB
                that has the same ObjectID. */
        do
        {
    #endif /* (CAN_MULTIPLEXED_TRANSMISSION == STD_ON) */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u8MbIndex = ((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;

            /* Is the MB empty?
                This test is a bit early; the bTxGuard is not set yet and someone else can grab this MB before we reserve it
                but it saves setting the guard on full or cancelled MBs only to discover they are not empty and clearing the guard again. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            #if (CAN_HW_TRANSMIT_CANCELLATION == STD_ON)
                const uint32 u32MbCodeMask = (0U != (REG_READ32( FLEXCAN_MCR(u8HwOffset) ) & FLEXCAN_MCR_AEN_U32)) ? FLEXCAN_MBCS_CODE_U32 : FLEXCAN_MBCS_CODE_EXCEPT_BUSY_U32;
                if( (FLEXCAN_MBCS_CODETX_U32) == (uint32)(REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex))) & u32MbCodeMask))
            #else
                if ( (FLEXCAN_MBCS_CODETX_U32) == (uint32)(REG_READ32( FLEXCAN_MB((u8HwOffset), (uint32)(u16MBGlobalIndex))) & (uint32)(FLEXCAN_MBCS_CODE_EXCEPT_BUSY_U32)) )
            #endif
            {
                /*
                (CAN212) The function Can_Write shall perform following actions if the hardware transmit object is free: The mutex for that HTH is set to 'signaled';
                        the ID, DLC and SDU are put in a format appropriate for the hardware; All necessary control operations to initiate the transmit are done;
                        The mutex for that HTH is released; The function returns with E_OK.
                */
                /* Test the GUARD MASK and the INTERRUPT FLAG.
                     Cannot operate on locked out MBs (re-entry).. also cannot operate on MBs for which the Tx confirmation has not been sent yet.*/
                if ( (boolean)FALSE == (Can_ControllerStatuses[u8CtrlId].bTxGuard[u8MbIndex]) )
                {
                    /* Interrupt flag is not set for this MB this meaning MB is not in progress. */
                    /* The mutex for that HTH is set to 'signaled': The guard is 0, the MB is not locked out at the moment -> lock it out. */
                    Can_ControllerStatuses[u8CtrlId].bTxGuard[u8MbIndex] = (boolean)TRUE;

                    /* Write data into the Message buffer for transition*/
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                    eReturnValue = Can_FlexCan_UpdateMB(u8CtrlId, u16MBGlobalIndex, PduInfo, bEnabledFD);
                #else
                    eReturnValue = Can_FlexCan_UpdateMB(u8CtrlId, u16MBGlobalIndex, PduInfo, (boolean) FALSE);
                #endif /* (CAN_FD_MODE_ENABLE == STD_ON) */

                    Can_ControllerStatuses[u8CtrlId].bTxGuard[u8MbIndex] = (boolean)FALSE;
                }
                else
                {
                    /* MB is locked out because software flag (Guart bit) is set. */
                    eReturnValue = FLEXCAN_STATUS_BUSY;

                }
            }
            else /* else of "if(FLEXCAN_MBCS_CODETX_U32==(uint32)(REG_READ32( FLEXCAN_MB((u8HwOffset), (u8MbIndex))) & (uint32)(FLEXCAN_MBCS_CODE_U32)))" */
            /* MB is not empty */
            {
                    /* MB is not empty. */
                    eReturnValue = FLEXCAN_STATUS_BUSY;
            }


    #if (CAN_MULTIPLEXED_TRANSMISSION == STD_ON)
            u16MBGlobalIndex++;

        } while ( (u16MBGlobalIndex < pCanMbConfigContainer->uMessageBufferConfigCount) &&
                   /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                  (((pCanMbConfigContainer->pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u32HWObjID == Hth) &&
                  (FLEXCAN_STATUS_BUSY == eReturnValue)
                );
    #endif /* (CAN_MULTIPLEXED_TRANSMISSION == STD_ON) */

    #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
        }
        else
        {
            eReturnValue = FLEXCAN_STATUS_BUSY;
        }
    #endif
    #if (CAN_DEV_ERROR_DETECT == STD_ON)
    }
    else
    {
        eReturnValue = (Std_ReturnType)E_NOT_OK;
    }
#endif /* (CAN_DEV_ERROR_DETECT == STD_ON) */
    return (eReturnValue);
}

/*================================================================================================*/
/**
* @brief          Local function for calling notification function to notify upper layer from ISR when Interrupt mode selected.
* @details        Processes Tx interrupt flags.
*               This routine is called by:
*                - Can_IsrFC##FC##_UNI() / Can_IsrFC##FC##_##Name() from Can_Irq.c file.
*
* @param[in]      controller CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      mbindex_start: index of start MB which will be resolved
*                 mbindex_end:   index of end MB which will be resolved
*
* @pre            MB is configured for Tx.
* @post           CanIf is informed with cancellation or transmit success.
*
*/
#if ((CAN_ERROR_NOTIFICATION_ENABLE == STD_ON) || (CAN_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_TX_RX_INTR_SUPPORTED == STD_ON))
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
void Can_FlexCan_ProcessTx(const uint8 controller,const uint8 mbindex_start, const uint8 mbindex_end)
{
    uint16 u16MbGlobalIndex = 0U;
    /* Variable for indexing the MBs. */
    uint8 u8MbIndex = 0U;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Variable for determining the mash bit in the IFLAGx register for current MB. */
    uint32 u32TempFlag = 0U;
    /* Variable for storing the value of IFLAG register. */
    uint32 u32IflagReg = 0U;
    /* Variable for storing the value of IMASKx register. */
    uint32 u32ImaskReg = 0U;
    /* Variable for determining the IFLAG register for every MB: IFLAGx */
    uint8 u8IflagRegIndex = 0U;
    /* Variable for storing the mask for this ISR. */
    uint32 u32BoundaryMask = 0U;

    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used*/
    u8HwOffset = CanStatic_pControlerDescriptors[controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    u8MbIndex = mbindex_start;
    for (u8IflagRegIndex = ((uint8)((uint8)mbindex_start >> FLEXCAN_MB_SHIFT5BIT_U8)); u8IflagRegIndex <= ((uint8)((uint8)mbindex_end >> FLEXCAN_MB_SHIFT5BIT_U8)); u8IflagRegIndex++)
    {
        /* Calculate Boundary mask for a MBs range in this ISR */
        /* example: mbindex_start = 3, mbindex_end = 12 (just in IFLAG1)
        *        u32BoundaryMask  = 0xFFFF FFF8
        *        u32BoundaryMask  = 0xFFFF FFF8 & 0x0000 1FFF
        *        u32BoundaryMask  = 0x0000 1FF8
        *        u32BoundaryMask  = 0b0000 0000 0000 0001 1111 1111 1000
        *        => masked for indexes from 3 to 12
        *        in this ISR, driver just process MBs that have index from 3 to 12, other cases: (u32IflagReg & u32TempFlag) = 0.
        */
        u32BoundaryMask = FLEXCAN_NO_MASK_U32;
        if (u8IflagRegIndex == ((uint32)mbindex_start >> FLEXCAN_MB_SHIFT5BIT_U8))
        {
            u32BoundaryMask = (FLEXCAN_NO_MASK_U32 << ((uint32)mbindex_start & FLEXCAN_MASK_32BITS_U32));
        }
        if (u8IflagRegIndex == ((uint32)mbindex_end >> FLEXCAN_MB_SHIFT5BIT_U8))
        {
            u32BoundaryMask &= ~(FLEXCAN_NO_MASK_U32 << (((uint32)mbindex_end & FLEXCAN_MASK_32BITS_U32) + (uint32)1U));
        }
        /* Get the content of IFLAG register for which corresponds this MB. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32IflagReg = (Can_ControllerStatuses[controller].u32MBInterruptTxMask[u8IflagRegIndex]) & u32BoundaryMask;
    #ifndef ERR_IPV_FLEXCAN_0015
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32IflagReg &= REG_READ32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanIflag);// PRQA S 2843
    #endif
        /* check for MBs that are Tx Interrupt and has flag set and inside the range of this ISR */
        while ((u32IflagReg != 0U) && (u8MbIndex <= mbindex_end))
        {
            /* Calculate the bit in the IFLAG/IMASK register allocated to a MB */
            u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);
            /* Check the interrupt flag of the current MB. */
            if ((uint32)0x0U != (u32IflagReg & u32TempFlag))
            {
                /*Get the content of IMASK register for which corresponds this MB. */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u32ImaskReg = REG_READ32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanImask);// PRQA S 2843
                /* Check for spurious interrupt. */
                if ((uint32)u32TempFlag == (u32ImaskReg & u32TempFlag))
                {
                    u16MbGlobalIndex = Can_ControllerStatuses[controller].u16MBMapping[u8MbIndex];
                    Can_FlexCan_ProcessTxPoll(controller, u16MbGlobalIndex, u32TempFlag, u8IflagRegIndex);
                }
                else
                {
                    /*Clear interrupt status flag when spurious interrupt is detected*/
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    REG_WRITE32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanIflag, u32TempFlag);// PRQA S 2843
                }
                u32IflagReg &= ~u32TempFlag;
            }
            u8MbIndex++;
        }
        /* Update MB index for next register loop check */
        u8MbIndex = (u8IflagRegIndex + 1U) * 32U;
    }
}
#endif /* (CAN_TX_RX_INTR_SUPPORTED == STD_ON) */

/*================================================================================================*/
/**
* @brief          Service to perform the polling of TX confirmation and TX cancellation confirmation
* @details        This routine is called by:
*               - Can_MainFunction_Write() from Can.c file.
*
* @pre            The controller must be configured for transmit in polling mode and at least one MB is configured for Tx.
* @post           Process the transmission data in case of availability.
*
*
*/
#if (CAN_TXPOLL_SUPPORTED == STD_ON)

void Can_FlexCan_MainFunctionWrite(void)
{
    /* Variable for indexing the controllers. */
    uint8 u8CtrlId = 0U;
    uint16 u16CtrlGlobalIndex;
    /* Variable for determining the mash bit in the IFLAGx register for current MB. */
    uint32 u32TempFlag = 0U;
    /* Variable for storing the value of IFLAG register. */
    uint32 u32IflagReg = 0U;
    /* Variable for indexing the MBs. */
    uint8 u8MbIndex = 0U;
    /* Variable for determining the IFLAG register for every MB: IFLAGx */
    uint8 u8IflagRegIndex = 0U;

    /* Loop through all configured controller descriptors. */
    for ( u16CtrlGlobalIndex = Can_pCurrentConfig->uCanFirstHTHIndex; u16CtrlGlobalIndex < Can_pCurrentConfig->MBConfigContainer.uMessageBufferConfigCount; u16CtrlGlobalIndex++)
    {
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u8CtrlId = Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16CtrlGlobalIndex].u8ControllerId;

        /* Check whether the controller is enabled and whether Tx polling is used for this controller. */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if ( (FLEXCAN_NULL_OFFSET_U8 != CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset) && \
             ((boolean)TRUE == Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16CtrlGlobalIndex].CanHwObjectUsesPolling) \
           )
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u8MbIndex = Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16CtrlGlobalIndex].u8HWMBIndex;
            /* Calculate the bit in the IFLAG/IMASK register allocated to a MB */
            u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);
            /* Calculate the index of the IFLAG/IMASK register. */
            u8IflagRegIndex = (uint8)((uint8)u8MbIndex >> FLEXCAN_MB_SHIFT5BIT_U8);
            /* Get the content of IFLAG register for which corresponds this MB. */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u32IflagReg = REG_READ32(Can_IflagImask[u8IflagRegIndex][CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset].u32CanIflag);
            if ( (uint32)0x0U != (u32IflagReg & u32TempFlag) )
            {
                /* Enabled & TxPoll used. Process Tx interrupt flags. */
                Can_FlexCan_ProcessTxPoll(u8CtrlId, u16CtrlGlobalIndex, u32TempFlag, u8IflagRegIndex);
            }
        }
    }

}

/*================================================================================================*/
/**
* @brief          Function called at fixed cyclic time, with polling of all the MessageBuffer referenced to writepoll
* @details        Service for performs the polling of TX confirmation and TX cancellation confirmation when CAN_TX_PROCESSING is set to POLLING.
*                 This routine is called by:
*                 - CanIf or an upper layer according to Autosar requirements.
*
* @api
*
* @pre            Driver must be initialized.
* @post           Send the data from that MB that is configured for Tx.
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
#if (CAN_MAINFUNCTION_MULTIPLE_WRITE == STD_ON)
void Can_FlexCan_MainFunctionMultipleWritePoll(uint8 writepoll)
{
    /* Variable for indexing the controllers. */
    uint8 u8CtrlId = 0U;
    uint16 u16CtrlGlobalIndex;
    /* Variable for determining the mash bit in the IFLAGx register for current MB. */
    uint32 u32TempFlag = 0U;
    /* Variable for storing the value of IFLAG register. */
    uint32 u32IflagReg = 0U;
    /* Variable for indexing the MBs. */
    uint8 u8MbIndex = 0U;
    /* Variable for determining the IFLAG register for every MB: IFLAGx */
    uint8 u8IflagRegIndex = 0U;

    if ( NULL_PTR != Can_pCurrentConfig )
    {
                /* Parse through all TX configured message buffer */
                for ( u16CtrlGlobalIndex = Can_pCurrentConfig->uCanFirstHTHIndex; u16CtrlGlobalIndex < Can_pCurrentConfig->MBConfigContainer.uMessageBufferConfigCount; u16CtrlGlobalIndex++)
                {
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    u8CtrlId = Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16CtrlGlobalIndex].u8ControllerId;

                    /*  Poll only the Tx MB which is referenced by Can_FlexCan_MainFunctionMultipleWritePoll */
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    /*  Poll only the Tx MB which is referenced by Can_FlexCan_MainFunctionMultipleWritePoll */
                    if ((writepoll == Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16CtrlGlobalIndex].u32CanMainFuncRWPeriodRef) && \
                         (FLEXCAN_NULL_OFFSET_U8 != CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset) && \
                         ((boolean)TRUE == Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16CtrlGlobalIndex].CanHwObjectUsesPolling) \
                        )
                    {
                        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                        u8MbIndex = Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16CtrlGlobalIndex].u8HWMBIndex;
                        /* Calculate the bit in the IFLAG/IMASK register allocated to a MB */
                        u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);
                        /* Calculate the index of the IFLAG/IMASK register. */
                        u8IflagRegIndex = (uint8)((uint8)u8MbIndex >> FLEXCAN_MB_SHIFT5BIT_U8);
                        /* Get the content of IFLAG register for which corresponds this MB. */
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                        u32IflagReg = REG_READ32(Can_IflagImask[u8IflagRegIndex][CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset].u32CanIflag);
                        if ( (uint32)0x0U != (u32IflagReg & u32TempFlag) )
                        {
                            /* Enabled & TxPoll used. Process Tx interrupt flags. */
                            Can_FlexCan_ProcessTxPoll(u8CtrlId, u16CtrlGlobalIndex, u32TempFlag, u8IflagRegIndex);
                        }
                    }
                }
    }
}
#endif /* (CAN_MAINFUNCTION_MULTIPLE_WRITE == STD_ON) */
#endif /* (CAN_TXPOLL_SUPPORTED == STD_ON) */

/*================================================================================================*/
/**
* @brief          Local function for calling notification function to notify upper layer from ISR when Interrupt mode selected.
* @details        Processes Rx interrupt flags.
                  This routine is called by:
                    - Can_IsrFC##FC##_UNI() / Can_IsrFC##FC##_##Name() from Can_Irq.c file
*
* @param[in]      controller    CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      mbindex_start first MB to process
* @param[in]      mbindex_end last MB to process
*
* @pre            MB is configured for Rx.
* @post           Inform CanIf in case a data frame was received.
*
*
*/
#if ((CAN_ERROR_NOTIFICATION_ENABLE == STD_ON) || (CAN_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_TX_RX_INTR_SUPPORTED == STD_ON))
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
void Can_FlexCan_ProcessRx(const uint8 controller, const uint8 mbindex_start,const uint8 mbindex_end)
{
    uint16 u16MbGlobalIndex = 0U;
    /* Variable for indexing the MBs. */
    uint8 u8MbIndex = 0U;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Variable for determining the mash bit in the IFLAGx register for current MB. */
    uint32 u32TempFlag = 0U;
    /* Variable for storing the value of IFLAG register. */
    uint32 u32IflagReg = 0U;
    /* Variable for storing the value of IMASKx register. */
    uint32 u32ImaskReg = 0U;
    /* Variable for determining the IFLAG register for every MB: IFLAGx */
    uint8 u8IflagRegIndex = 0U;
    /* Variable for storing the mask for this ISR. */
    uint32 u32BoundaryMask = 0U;

    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used*/
    u8HwOffset = CanStatic_pControlerDescriptors[controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    u8MbIndex = mbindex_start;
    for (u8IflagRegIndex = ((uint8)((uint8)mbindex_start >> FLEXCAN_MB_SHIFT5BIT_U8)); u8IflagRegIndex <= ((uint8)((uint8)mbindex_end >> FLEXCAN_MB_SHIFT5BIT_U8)); u8IflagRegIndex++)
    {
        /* Calculate Boundary mask for a MBs range in this ISR */
        /* example: mbindex_start = 3, mbindex_end = 12 (just in IFLAG1)
        *        u32BoundaryMask  = 0xFFFF FFF8
        *        u32BoundaryMask  = 0xFFFF FFF8 & 0x0000 1FFF
        *        u32BoundaryMask  = 0x0007 FFF8
        *        u32BoundaryMask  = 0b0000 0000 0000 0001 1111 1111 1000
        *        => masked for indexes from 3 to 12
        *        in this ISR, driver just process MBs that have index from 3 to 12.
        */
        u32BoundaryMask = FLEXCAN_NO_MASK_U32;
        if (u8IflagRegIndex == ((uint32)mbindex_start >> FLEXCAN_MB_SHIFT5BIT_U8))
        {
            u32BoundaryMask &= (FLEXCAN_NO_MASK_U32 << ((uint32)mbindex_start & FLEXCAN_MASK_32BITS_U32));// PRQA S 2986
        }
        if (u8IflagRegIndex == ((uint32)mbindex_end >> FLEXCAN_MB_SHIFT5BIT_U8))
        {
            u32BoundaryMask &= ~(FLEXCAN_NO_MASK_U32 << (((uint32)mbindex_end & FLEXCAN_MASK_32BITS_U32) + (uint32)1U));
        }
        u32IflagReg = (Can_ControllerStatuses[controller].u32MBInterruptRxMask[u8IflagRegIndex]) & u32BoundaryMask;
        /* Get the content of IFLAG register for which corresponds this MB. */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u32IflagReg &= REG_READ32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanIflag);
        /* check for MBs that are Tx Interrupt and has flag set and inside the range of this ISR */
        while ((u32IflagReg != 0U) && (u8MbIndex <= mbindex_end))
        {
            /* Calculate the bit in the IFLAG/IMASK register allocated to a MB */
            u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);
            /* Check the interrupt flag of the current MB. */
            if ((uint32)0x0U != (u32IflagReg & u32TempFlag))
            {
                /*Get the content of IMASK register for which corresponds this MB. */
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u32ImaskReg = REG_READ32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanImask);
                /* Check for spurious interrupt. */
                if ((uint32)u32TempFlag == (u32ImaskReg & u32TempFlag))
                {
                #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( (CAN_CONTROLLERCONFIG_RXFIFO_U32 == ((Can_pControlerDescriptors[controller].u32Options) & CAN_CONTROLLERCONFIG_RXFIFO_U32)) && \
                         (u8MbIndex <= (Can_pCurrentConfig->ControlerDescriptors[controller].u8RxFiFoUsedMb - (uint8)1U))
                       )
                    {
                        Can_FlexCan_ProcessRxFifo(controller, u8MbIndex, u32TempFlag);
                    }
                    else
                    {
                #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
                        u16MbGlobalIndex = Can_ControllerStatuses[controller].u16MBMapping[u8MbIndex];
                        Can_FlexCan_ProcessRxNormal(controller, u16MbGlobalIndex, u32TempFlag, u8IflagRegIndex);
                #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                    }
                #endif
                }
                else
                {
                    /*Clear interrupt status flag when spurious interrupt is detected*/
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    REG_WRITE32(Can_IflagImask[u8IflagRegIndex][u8HwOffset].u32CanIflag, u32TempFlag);// PRQA S 2843
                }
                u32IflagReg &= ~u32TempFlag;
            }
            u8MbIndex++;
        }
        /* Update MB index for next register loop check */
        u8MbIndex = (u8IflagRegIndex + 1U) * 32U;
    }
}
#endif /* (CAN_TX_RX_INTR_SUPPORTED == STD_ON) */


/*================================================================================================*/
/**
* @brief          Service to perform the polling of RX indications.
* @details        Processes Rx interrupt flags.
*                 This routine is called by:
*                    - Can_MainFunction_Read() from Can.c file.
*
* @pre            The controller must be configured for receive in polling mode and at least one MB is configured for Rx.
* @post           Process the reception data in case of availability.
*
*
*/
#if (CAN_RXPOLL_SUPPORTED == STD_ON)

void Can_FlexCan_MainFunctionRead(void)
{
    /* Variable for indexing the controllers. */
    uint8 u8CtrlId = 0U;
    uint16 u16MBGlobalIndex = 0U;
    /* Variable for indexing the MBs. */
    uint8 u8MbIndex = 0U;
    /* Variable for determining the mash bit in the IFLAGx register for current MB. */
    uint32 u32TempFlag = 0U;
    /* Variable for storing the value of IFLAG register. */
    uint32 u32IflagReg = 0U;
    /* Variable for determining the IFLAG register for every MB: IFLAGx */
    uint8 u8IflagRegIndex = 0U;

    /* Loop through all configured controller descriptors. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    for (u16MBGlobalIndex = 0U; u16MBGlobalIndex < (uint16)Can_pCurrentConfig->uCanFirstHTHIndex; u16MBGlobalIndex++)
    {
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        u8CtrlId = Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex].u8ControllerId;
        /*
           (CAN108) The function Can_MainFunction_Read shall perform the polling of RX indications when CanRxProcessing is set to POLLING.
        */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if ( (FLEXCAN_NULL_OFFSET_U8 != CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset) && \
             ((boolean)TRUE == Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex].CanHwObjectUsesPolling) \
           )
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u8MbIndex = ((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;
            #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (CAN_CONTROLLERCONFIG_ERFIFO_U32 == ((Can_pControlerDescriptors[u8CtrlId].u32Options) & CAN_CONTROLLERCONFIG_ERFIFO_U32)) &&
                (u8MbIndex == (uint8)0xFFU)
            )
            {
                (void)FlexCAN_RX_EnhanceFifo_Data_Read_Polling(u8CtrlId);
            }
            else
            {
            #endif /* (CAN_ENHANCE_FIFO_ENABLE == STD_ON) */
                #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                if ( (CAN_CONTROLLERCONFIG_RXFIFO_U32 == ((Can_pControlerDescriptors[u8CtrlId].u32Options) & CAN_CONTROLLERCONFIG_RXFIFO_U32)) &&
                    (u8MbIndex == (uint8)0U)
                )
                {
                    for (u8MbIndex = (uint8)FLEXCAN_FIFOFRAME_INT_INDEX_U8; u8MbIndex <= (uint8)FLEXCAN_FIFOOVERFLOW_INT_INDEX_U8; u8MbIndex++)
                    {
                        /* Calculate the bit in the IFLAG/IMASK register allocated to a MB */
                        u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);
                        /* Get the content of IFLAG register for which corresponds this MB. */
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                        u32IflagReg = REG_READ32(Can_IflagImask[FLEXCAN_IMASK1_INDEX_U8][CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset].u32CanIflag);
                        if ((uint32)0x0U != (u32IflagReg & u32TempFlag))
                        {
                            Can_FlexCan_ProcessRxFifo(u8CtrlId, u8MbIndex, u32TempFlag);
                        }
                    }
                }
                else
                {
                #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
                    /* Calculate the index of the IFLAG/IMASK register. */
                    u8IflagRegIndex = (uint8)((uint8)u8MbIndex >> FLEXCAN_MB_SHIFT5BIT_U8);
                    /* Calculate the bit in the IFLAG/IMASK register allocated to a MB */
                    u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);
                    /* Get the content of IFLAG register for which corresponds this MB. */
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    u32IflagReg = REG_READ32(Can_IflagImask[u8IflagRegIndex][CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset].u32CanIflag);
                    if ((uint32)0x0U != (u32IflagReg & u32TempFlag))
                    {
                        Can_FlexCan_ProcessRxNormal(u8CtrlId, u16MBGlobalIndex, u32TempFlag, u8IflagRegIndex);
                    }
                #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                }
                #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
            #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
            }
            #endif /* (CAN_ENHANCE_FIFO_ENABLE == STD_ON) */
        }
    }
}

/*================================================================================================*/
/**
* @brief          Function called at fixed cyclic time, with polling of all the MessageBuffer referenced to .readpoll
* @details        Service for performs the polling of RX indications when CAN_RX_PROCESSING is set to POLLING.
*                 This routine is called by:
*                 - CanIf or an upper layer according to Autosar requirements.
*
* @api
* @pre            Driver must be initialized.
* @post           Receive the data from that MB that is configured for Rx.
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
#if (CAN_MAINFUNCTION_MULTIPLE_READ == STD_ON)
void Can_FlexCan_MainFunctionMultipleReadPoll( uint8 readpoll)
{
    /* Variable for indexing the controllers. */
    uint8 u8CtrlId = 0U;
    uint16 u16MBGlobalIndex = 0U;
    /* Variable for indexing the MBs. */
    uint8 u8MbIndex = 0U;
    /* Variable for determining the mash bit in the IFLAGx register for current MB. */
    uint32 u32TempFlag = 0U;
    /* Variable for storing the value of IFLAG register. */
    uint32 u32IflagReg = 0U;
    /* Variable for determining the IFLAG register for every MB: IFLAGx */
    uint8 u8IflagRegIndex = 0U;

    if (NULL_PTR != Can_pCurrentConfig)
    {
        /* Loop through all configured controller descriptors. */
        for (u16MBGlobalIndex = 0U; u16MBGlobalIndex < Can_pCurrentConfig->uCanFirstHTHIndex; u16MBGlobalIndex++)
        {
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            u8CtrlId = Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex].u8ControllerId;
            /*
                (CAN108) The function Can_MainFunction_Read shall perform the polling of RX indications when CanRxProcessing is set to POLLING.
            */
            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
            if ((readpoll == Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex].u32CanMainFuncRWPeriodRef) && \
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                (FLEXCAN_NULL_OFFSET_U8 != CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset) && \
                    ((boolean)TRUE == Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u16MBGlobalIndex].CanHwObjectUsesPolling) \
                )
            {
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u8MbIndex = ((Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr) + u16MBGlobalIndex)->u8HWMBIndex;
                #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                if ( (CAN_CONTROLLERCONFIG_ERFIFO_U32 == ((Can_pControlerDescriptors[u8CtrlId].u32Options) & CAN_CONTROLLERCONFIG_ERFIFO_U32)) &&
                    (u8MbIndex == (uint8)0xFFU))
                {
                    (void)FlexCAN_RX_EnhanceFifo_Data_Read_Polling(u8CtrlId);
                }
                else
                {
                #endif /* (CAN_ENHANCE_FIFO_ENABLE == STD_ON) */
                    #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( (CAN_CONTROLLERCONFIG_RXFIFO_U32 == ((Can_pControlerDescriptors[u8CtrlId].u32Options) & CAN_CONTROLLERCONFIG_RXFIFO_U32)) &&
                        (u8MbIndex == (uint8)0U)
                    )
                    {
                        for (u8MbIndex = (uint8)FLEXCAN_FIFOFRAME_INT_INDEX_U8; u8MbIndex <= (uint8)FLEXCAN_FIFOOVERFLOW_INT_INDEX_U8; u8MbIndex++)
                        {
                            /* Calculate the bit in the IFLAG/IMASK register allocated to a MB */
                            u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);
                            /* Get the content of IFLAG register for which corresponds this MB. */
                            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                            /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                            u32IflagReg = REG_READ32(Can_IflagImask[FLEXCAN_IMASK1_INDEX_U8][CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset].u32CanIflag);
                            if ((uint32)0x0U != (u32IflagReg & u32TempFlag))
                            {
                                Can_FlexCan_ProcessRxFifo(u8CtrlId, u8MbIndex, u32TempFlag);
                            }
                        }
                    }
                    else
                    {
                    #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
                        /* Calculate the index of the IFLAG/IMASK register. */
                        u8IflagRegIndex = (uint8)((uint8)u8MbIndex >> FLEXCAN_MB_SHIFT5BIT_U8);
                        /* Calculate the bit in the IFLAG/IMASK register allocated to a MB */
                        u32TempFlag = ((uint32)0x01U) << ((uint32)u8MbIndex & FLEXCAN_MASK_32BITS_U32);
                        /* Get the content of IFLAG register for which corresponds this MB. */
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                        u32IflagReg = REG_READ32(Can_IflagImask[u8IflagRegIndex][CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset].u32CanIflag);
                        if ((uint32)0x0U != (u32IflagReg & u32TempFlag))
                        {
                            Can_FlexCan_ProcessRxNormal(u8CtrlId, u16MBGlobalIndex, u32TempFlag, u8IflagRegIndex);
                        }
                    #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                    }
                    #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
                #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
                }
                #endif /* (CAN_ENHANCE_FIFO_ENABLE == STD_ON) */
            }
        }
    }
}
#endif /* (CAN_MAINFUNCTION_MULTIPLE_READ == STD_ON) */

#endif /* (CAN_RXPOLL_SUPPORTED == STD_ON) */

/*================================================================================================*/
/**
* @brief          Service to perform the polling of CAN status register flags to detect transition of CAN Controller state
* @details        The function Can_MainFunction_Mode shall implement the polling of CAN status register flags to detect transition of CAN Controller state
*
* @pre
* @post
*
*/

void Can_FlexCan_MainFunctionMode(void)
{
    /* Variable for indexing the controllers. */
    uint8 u8CtrlIndex = 0U;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Old and new MCR status Register*/

    uint32 u32NewMcr = 0U;

    /* Loop through all configured controller descriptors. */
    for ( u8CtrlIndex = (uint8)0U; u8CtrlIndex < (uint8)CanStatic_pCurrentConfig->u8ControllersConfigured; u8CtrlIndex++)
    {
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        if ( (FLEXCAN_NULL_OFFSET_U8 != CanStatic_pControlerDescriptors[u8CtrlIndex].u8ControllerOffset) )
        {
            if(CAN_CS_SLEEP != Can_ControllerStatuses[u8CtrlIndex].ControllerState)
            {
                /* Get the hardware offset for this controller. */

                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlIndex].u8ControllerOffset;
                #ifdef FLEXCAN_E_OFFSET
                if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
                {
                    return;
                }
                #endif
                /*
                    (CAN373) The function Can_Mainfunction_Mode shall call the function CanIf_ControllerModeIndication to notify the upper layer about a successful
                             state transition of the CAN controller, in case the state transition was triggered by function Can_SetControllerMode.
                */

                /* We have to look for all the possible transitions*/

                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
                 u32NewMcr = (uint32)(REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_NOTRDY_U32);


                /*Check if logical state is synchronized with hardware state*/
                if((FLEXCAN_MCR_NOTRDY_U32 == u32NewMcr) && (CAN_CS_STARTED == Can_ControllerStatuses[u8CtrlIndex].ControllerState))
                {
            #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
                    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                    REG_WRITE32(FLEXCAN_MCR(u8HwOffset), ((~FLEXCAN_PNET_ENABLE_U32) & u32NewMcr));
                    Can_ControllerStatuses[u8CtrlIndex].eCanIcomState = CAN_ICOM_DEACTIVATED;
            #endif
                    Can_ControllerStatuses[u8CtrlIndex].ControllerState = CAN_CS_STOPPED;
                    CanIf_ControllerModeIndication(u8CtrlIndex, CAN_CS_STOPPED);
                }
                else if ((FLEXCAN_MCR_NOTRDY_U32 != u32NewMcr) && (CAN_CS_STOPPED == Can_ControllerStatuses[u8CtrlIndex].ControllerState))
                {

                    Can_ControllerStatuses[u8CtrlIndex].ControllerState = CAN_CS_STARTED;
                    CanIf_ControllerModeIndication(u8CtrlIndex, CAN_CS_STARTED);
                }
                else
                {
                /* deliberately left blank to avoid MISRA violation (Rule 14.10 ) */
                }
            }
        }
    }
}


/*================================================================================================*/
/**
* @brief          Local function for calling notification function to notify upper layer during Can_MainFunction_BusOff if polling is selected or from ISR when Interrupt mode selected.
* @details        Local function for calling notification function to notify upper layer during
*                 Can_MainFunction_BusOff if polling is selected or from ISR when Interrupt mode selected.
*                 This routine is called by:
*                  - Can_IPW_ProcessBusOff() from Can.c file.
*
* @param[in]      controller    CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
*
* @pre            A busoff condition must to be fulfilled.
* @post           Status flag is cleared.
*
*/
void Can_FlexCan_ProcessBusOff(uint8 controller)
{
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    /* Clear the ESR[BOFF_INT] bus off interrupt flag (w1c). */
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    REG_WRITE32( FLEXCAN_ESR(u8HwOffset), (FLEXCAN_ESR_BOFFINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
}

/*================================================================================================*/
/**
* @brief          This function checks if a BusOff has occurred for the given controller.
* @details        This routine is called by:
*                  - Can_MainFunction_BusOff() from Can.c file.
*
* @param[in]      controller    CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
*
* @return        Std_ReturnType
* @retval        E_OK BusOff detected
* @retval        E_NOT_OK BusOff not detected
*
* @pre            A request for busoff checking is required.
* @post           Report the occurence or not for an busoff event.
*
*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
Std_ReturnType Can_FlexCan_CheckBusOff( uint8 controller)
{
    /* Return value. */
    uint8 eReturnValue = (uint8)E_NOT_OK;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;

    /* Get the hardware offset for this controller. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eReturnValue;
    }
    #endif
    /* Check Busoff flag if it's set. */
     /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
     /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
     /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    if ( FLEXCAN_ESR_BOFFINT_U32 == (FLEXCAN_ESR_BOFFINT_U32 & (uint32)REG_READ32( FLEXCAN_ESR(u8HwOffset))) )
    {
        /* Controller is in BusOff state. */
        eReturnValue = (uint8)E_OK;
    }

    return (eReturnValue);
}


/*================================================================================================*/
/*
* @brief          Set controller into Pretended Networking mode with the ConfigurationID valid.
* @details        This function is API which support the Pretended Networking featrue. After this function is called, it will configure for controller with information in the configurationIDs (corresponding with ID valid )
*                 This routine is called by:
*                  - Can_SetIcomConfiguration() from Can.c file.
*
* @param[in]      Controller    CAN controller for which the init shall be done. Based on configuration order list (CanControllerId).
* @param[in]      u8ConfigIcomIndex the ID of CanIcomConfig
*
* @return        Std_ReturnType Result of the clock switch operation.
* @retval        E_OK  Configure was ok.
* @retval        E_NOT_OK  Configure was not ok.
*
* @pre            Driver must be initialized and all the controllers must be in Stop state.
*
* @note           At the momen, Just have Calypso to support this feature, base on ASR421.
*/

#if(CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
Std_ReturnType Can_FlexCan_SetIcomConfig(uint8 u8Controller, uint8 u8ConfigIcomIndex)
{
    uint32 u32RegisterValue = 0U;

    /* Variable for store value of timeout*/
#if (CAN_PRETENDED_TIMEOUT_CHECK==STD_ON)
    uint32 u32Timercount = 0U;
#endif /* (CAN_PRETENDED_TIMEOUT_CHECK==STD_ON) */
    uint32 u32TotalElapsedTime = 0U;

    /* Variable for return status. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    volatile const Can_IcomConfigsType* CanIcomConfig;
    volatile const Can_IcomRxMessageConfigsType* CanIcomRxMessageConfig;
    volatile const Can_IcomRxMessageSignalType* CanIcomRxMessageSignalConfig;

    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8Controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eReturnValue;
    }
    #endif
    /* Get adress of structures of PNET mode. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    CanIcomConfig = &(CanStatic_pCurrentConfig->pCanIcomConfigs[u8ConfigIcomIndex]);
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    CanIcomRxMessageConfig = &(CanIcomConfig->pCanIcomRxMessageConfigs[0U]);
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    CanIcomRxMessageSignalConfig = &(CanIcomRxMessageConfig->pCanIcomRxMessageSignalConfigs[0U]);
    /* [SWS_CAN_00464]CanDrv is responsible to perform reconfiguration of the CAN Controller (incl. ICOM) according to the CanIcomConfig parameters for the  selected configuration (CanIcomConfigId). */
    /*Put the controller in freeze*/
    if ((Std_ReturnType)E_OK == Can_FlexCan_GotoFreezeMode(u8HwOffset))
    {
        /* Init PNET mode for controller */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_SET32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_PNET_ENABLE_U32);
        Can_ControllerStatuses[u8Controller].eCanIcomState = CAN_ICOM_ACTIVATED;
        /* ======================================== Write all parameter for PNET================================================= */
        /* Write parameter for registers relate to PNET mode */

    #if (CAN_PRETENDED_TIMEOUT_CHECK==STD_ON)
        /* Write value for CAN_CTRL2_PN[MATCHTO] */
        u32Timercount = (uint32)(CanIcomRxMessageConfig->CanIcomMissingMessageTimerValue);
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_WRITE32(FLEXCAN_CAN_CTRL2_PN(u8HwOffset), (uint32)u32Timercount);
    #endif
        /* Write value for CAN_FLT_ID1 register */
        u32RegisterValue = (uint32)(CanIcomRxMessageConfig->CanIcomMessageId);
    #if (CAN_EXTENDEDID == STD_ON)
            u32RegisterValue = u32RegisterValue | (uint32)0x40000000U;
    #else
            u32RegisterValue = u32RegisterValue << FLEXCAN_STANDARD_ID_SHIFT_U32;
    #endif
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_WRITE32(FLEXCAN_CAN_FLT_ID1(u8HwOffset), (uint32)(u32RegisterValue));
        /* Write value for CAN_FLT_ID2_IDMASK register */
        u32RegisterValue = (uint32)(CanIcomRxMessageConfig->CanIcomMessageIdMask);
    #if (CAN_EXTENDEDID == STD_ON)
            u32RegisterValue = u32RegisterValue | (uint32)0x40000000U;
    #else
            u32RegisterValue = u32RegisterValue << FLEXCAN_STANDARD_ID_SHIFT_U32;
    #endif
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_WRITE32(FLEXCAN_CAN_FLT_ID2_IDMASK(u8HwOffset), (uint32)(u32RegisterValue));
        if ((boolean)TRUE == CanIcomRxMessageConfig->CanFiltPayload)
        {
             /* Write value for CAN_FLT_DLC register */
            u32RegisterValue = (uint32)(CanIcomRxMessageSignalConfig->DLCLowValue) << 16U;
            u32RegisterValue |= (uint32)(CanIcomRxMessageSignalConfig->DLCHighValue);
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_WRITE32(FLEXCAN_CAN_FLT_DLC(u8HwOffset), (uint32)(u32RegisterValue));
            u32RegisterValue = 0U;
            /* Write value for CAN_PL1_HI register */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_WRITE32(FLEXCAN_CAN_PL1_HI(u8HwOffset), CanIcomRxMessageSignalConfig->CanIcomSignalValueHigh);
            /* Write value for CAN_PL1_LO register */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_WRITE32(FLEXCAN_CAN_PL1_LO(u8HwOffset), CanIcomRxMessageSignalConfig->CanIcomSignalValueLow);

            /* Write value for CAN_PL2_PLMASK_HI register */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_WRITE32(FLEXCAN_CAN_PL2_PLMASK_HI(u8HwOffset), CanIcomRxMessageSignalConfig->CanIcomSignalMaskHigh);
            /* Write value for CAN_PL2_PLMASK_LO register */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            REG_WRITE32(FLEXCAN_CAN_PL2_PLMASK_LO(u8HwOffset), CanIcomRxMessageSignalConfig->CanIcomSignalMaskLow);
        }
        /* ======================================== Configure mode for PNET================================================= */

        /* Configure the CAN_CTRL1_PN[WTOF_MSK] */
    #if (CAN_PRETENDED_TIMEOUT_CHECK==STD_ON)
        if (0U != u32Timercount)
        {
            u32RegisterValue = FLEXCAN_CTRL1_PN_WTOF_U32;
        }
        else
        {
            u32RegisterValue = 0U;
        }
    #endif
        /* Configure the CAN_CTRL1_PN[WUMF_MSK] Wake up by Match enabled*/
        u32RegisterValue = u32RegisterValue | FLEXCAN_CTRL1_PN_WUMF_U32;
        /* Filtering by both ID and payload */
        if ((boolean)TRUE == CanIcomRxMessageConfig->CanFiltPayload)
        {
            /* Configure the CAN_CTRL1_PN[PLFS] */
            switch(CanIcomRxMessageSignalConfig->CanIcomSignalOperation)
            {
                case (EQUAL):
                    /* Excatly payload filtering type */
                    u32RegisterValue = u32RegisterValue|(uint32)FLEXCAN_EXACTLY_PAYLOAD_U32;
                    break;
                case (GREATER):
                    /* Greater payload filtering type */
                    u32RegisterValue = u32RegisterValue|(uint32)FLEXCAN_GREATER_PAYLOAD_U32;
                    break;
                case (SMALLER):
                    /* Smaller payload filtering type */
                    u32RegisterValue = u32RegisterValue|(uint32)FLEXCAN_SMALLER_PAYLOAD_U32;
                    break;
                case (XOR):
                    /* Inside range payload filtering type */
                    u32RegisterValue = u32RegisterValue|(uint32)FLEXCAN_INSIDE_RANGE_PAYLOAD_U32;
                    break;
                default:
                    /* Prevent misra */
                    break;
            }
            u32RegisterValue = u32RegisterValue | (uint32)0x01U; /* mask for payload */
        }
        /* Configure the CAN_CTRL1_PN[IDFS] */
        switch(CanIcomRxMessageConfig->CanIcomIdOperation)
        {
            case (EXACTLY):
                /* Excatly ID filtering type */
                u32RegisterValue = u32RegisterValue|(uint32)FLEXCAN_EXACTLY_ID_U32;
                break;
            case (GREATER_MINNUM):
                /* Greater ID filtering type */
                u32RegisterValue = u32RegisterValue|(uint32)FLEXCAN_GREATER_ID_U32;
                break;
            case (SMALLER_MAXNUM):
                /* Smaller ID filtering type */
                u32RegisterValue = u32RegisterValue|(uint32)FLEXCAN_SMALLER_ID_U32;
                break;
            case (INSIDE_RANGE):
                /* Inside range ID filtering type */
                u32RegisterValue = u32RegisterValue|(uint32)FLEXCAN_INSIDE_RANGE_ID_U32;
                break;
            default:
                /* Prevent misra */
                break;
        }
        /* Configuration information for the combination type */
    #if (CAN_PRETENDED_COUNT_MESSAGE==STD_ON)
        u32RegisterValue = u32RegisterValue | (uint32)0x02U | (((uint32)CanIcomRxMessageConfig->CanIcomCounterValue) << 8U);
    #endif
        /* Write the configuration information in the CAN_CTRL1_PN register */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_WRITE32(FLEXCAN_CAN_CTRL1_PN(u8HwOffset), (uint32)u32RegisterValue);

        /* Change Can Controller back to normal mode */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_HALT_U32);
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32( FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FRZ_U32);
        u32TotalElapsedTime = 0U;

        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        while ( (FLEXCAN_MCR_FRZACK_U32 == ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_FRZACK_U32)) && \
                (u32TotalElapsedTime < Can_u32TicksDelayDuration) \
            )
        {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
        }

        if (u32TotalElapsedTime < Can_u32TicksDelayDuration)
        {
            eReturnValue = (Std_ReturnType)E_OK;
        }
    }

    return (eReturnValue);
}


/*================================================================================================*/
/*
* @brief          Set controller into normal mode with the ConfigurationID equal 0.
* @details        When the user use the Can_SetIcomConfiguration() with ConfigurationID equal 0. The Pretended Networking is disabled.
*                 This routine is called by:
*                  - Can_SetIcomConfiguration() from Can.c file.
*
* @param[in]      Controller    CAN controller for which the init shall be done.
*
* @return        Std_ReturnType Result of the clock switch operation.
* @retval        E_OK  Configure was ok.
* @retval        E_NOT_OK  Configure was not ok.
*
* @pre            Driver must be initialized and all the controllers must be in Stop state.
*
* @note           At the momen, Just have Calypso to support this feature, base on ASR421.
*/

Std_ReturnType Can_FlexCan_DeactivateIcom(uint8 u8Controller)
{
    uint8 u8HwOffset = 0U;
    uint32 u32TotalElapsedTime = 0U;

    /* Variable for return status. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;

    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8Controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eReturnValue;
    }
    #endif
    /* [SWS_CAN_00471] Pretended Networking shall be deactivated (i.e. CanDrv shall behave as when it is configured without Pretended Networking support) by calling Can_SetIcomConfiguration() with a configuration ID = 0. */
    /* put controller into the Freeze mode */
    if ((Std_ReturnType)E_OK == Can_FlexCan_GotoFreezeMode(u8HwOffset))
    {
        /* Deactivate the PNET mode */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32(FLEXCAN_MCR(u8HwOffset), FLEXCAN_PNET_ENABLE_U32);
        Can_ControllerStatuses[u8Controller].eCanIcomState = CAN_ICOM_DEACTIVATED;

        /* put controller out to the Freeze mode */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32(FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_HALT_U32);
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_BIT_CLEAR32(FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_FRZ_U32);

        u32TotalElapsedTime = 0U;

        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        while ( (FLEXCAN_MCR_FRZACK_U32 == ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_FRZACK_U32)) && \
                (u32TotalElapsedTime < Can_u32TicksDelayDuration) \
            )
        {
        #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
                u32TotalElapsedTime++;
        #else
                Mcal_DelayUs(1);
                u32TotalElapsedTime++;
        #endif
        }
        if (u32TotalElapsedTime <= Can_u32TicksDelayDuration)
        {
            eReturnValue = (Std_ReturnType)E_OK;
        }
    }

    return (eReturnValue);
}
/*================================================================================================*/
/* @violates @ref Can_Flexcan_c_REF_7 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
void Can_FlexCan_ProcessWakeupPN(uint8 u8controller)
{
    uint32 numbermbtemp = 0U;
    uint8 u8HwOffset = 0U;
    volatile uint32 can_numbermb = 0U;
    uint8 u8CanMbData[8U];
    uint8 u8DatabyteIndex = 0U;
    /* Identifies the HRH and its corresponding CAN Con-troller. */
    Can_HwType Mailbox;
    /* Pointer to the received L-PDU. */
    PduInfoType PduInfoPtr;

    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8controller].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    if(FLEXCAN_WU_MTC_WUMF_MSK_U32 ==((uint32)REG_READ32(FLEXCAN_CAN_WU_MTC(u8HwOffset)) & FLEXCAN_WU_MTC_WUMF_MSK_U32))
    {
        /* Wake-up by message wake-up */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_WRITE32(FLEXCAN_CAN_WU_MTC(u8HwOffset), FLEXCAN_WU_MTC_WUMF_MSK_W1C);
        /* [SWS_CAN_00468]If Pretended Networking is activated CanDrv shall call CanIf_RxIndication() if and only if the received message matches the wakeup conditions of the CanIcomConfig (see CanIcomWakeupCauses). */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        can_numbermb = (uint32)(((uint32)REG_READ32(FLEXCAN_CAN_CTRL1_PN(u8HwOffset)) & FLEXCAN_CTRL1_PN_NMATCH_U32) >> 8U);

        if (4U>can_numbermb)
        {
            can_numbermb = can_numbermb;
        }
        else
        {
            can_numbermb = 3U;
        }
        for (numbermbtemp = 0U; numbermbtemp <= can_numbermb; numbermbtemp++)
        {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            if (FLEXCAN_CAN_WMB_CS_IDE_U32 == (uint32)(REG_READ32(FLEXCAN_CAN_WMB_CS(u8HwOffset, (numbermbtemp))) & FLEXCAN_CAN_WMB_CS_IDE_U32))
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                Mailbox.CanId = (Can_IdType)(REG_READ32(FLEXCAN_CAN_WMB_ID(u8HwOffset, (numbermbtemp))) & FLEXCAN_CAN_WMB_ID_IDMB_U32);
            }
            else
            {
                /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                Mailbox.CanId = (Can_IdType)((REG_READ32(FLEXCAN_CAN_WMB_ID(u8HwOffset, (numbermbtemp))) & FLEXCAN_CAN_WMB_ID_IDMB_U32) >> FLEXCAN_STANDARD_ID_SHIFT_U32);
            }
            /* ID of the corresponding Hardware Object Range */
            Mailbox.Hoh = (Can_HwHandleType)numbermbtemp;
            /* ControllerId provided by CanIf clearly identify the corresponding controller */
            Mailbox.ControllerId = u8controller;
            /* length of the SDU in bytes */
            /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            PduInfoPtr.SduLength = (uint32)((uint32)(REG_READ32(FLEXCAN_CAN_WMB_CS(u8HwOffset, (numbermbtemp))) & FLEXCAN_CAN_WMB_CS_DLC_U32) >> 16U);
            /* Read the data of wake-up MB */
            for ( u8DatabyteIndex = (uint8)0U; u8DatabyteIndex < (uint8)PduInfoPtr.SduLength; u8DatabyteIndex++)
            {
                switch (u8DatabyteIndex)
                {
                    case (0U):
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        u8CanMbData[u8DatabyteIndex] = (uint8)((((uint32)REG_READ32(FLEXCAN_CAN_WMB_D03(u8HwOffset, (numbermbtemp)))) >> 24U)& (uint32)0xFF);
                        break;
                    case (1U):
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        u8CanMbData[u8DatabyteIndex] = (uint8)((((uint32)REG_READ32(FLEXCAN_CAN_WMB_D03(u8HwOffset, (numbermbtemp)))) >> 16U)& (uint32)0xFF);
                        break;
                    case (2U):
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        u8CanMbData[u8DatabyteIndex] = (uint8)((((uint32)REG_READ32(FLEXCAN_CAN_WMB_D03(u8HwOffset, (numbermbtemp)))) >> 8U)& (uint32)0xFF);
                        break;
                    case (3U):
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        u8CanMbData[u8DatabyteIndex] = (uint8)((((uint32)REG_READ32(FLEXCAN_CAN_WMB_D03(u8HwOffset, (numbermbtemp)))) >> 0U) & (uint32)0xFF);
                        break;
                    case (4U):
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        u8CanMbData[u8DatabyteIndex] = (uint8)(((uint32)REG_READ32(FLEXCAN_CAN_WMB_D47(u8HwOffset, (numbermbtemp))) >> 24U) & (uint32)0xFF);
                        break;
                    case (5U):
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        u8CanMbData[u8DatabyteIndex] = (uint8)(((uint32)REG_READ32(FLEXCAN_CAN_WMB_D47(u8HwOffset, (numbermbtemp))) >> 16U) & (uint32)0xFF);
                        break;
                    case (6U):
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        u8CanMbData[u8DatabyteIndex] = (uint8)(((uint32)REG_READ32(FLEXCAN_CAN_WMB_D47(u8HwOffset, (numbermbtemp))) >> 8U) & (uint32)0xFF);
                        break;
                    case (7U):
                        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                        u8CanMbData[u8DatabyteIndex] = (uint8)(((uint32)REG_READ32(FLEXCAN_CAN_WMB_D47(u8HwOffset, (numbermbtemp))) >> 0U) & (uint32)0xFF);
                        break;
                    default:
                        /* Prevent misra */
                        break;
                }
            }
            /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
            PduInfoPtr.SduDataPtr=&u8CanMbData[numbermbtemp];
            /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
            CanIf_RxIndication(&Mailbox, &PduInfoPtr );
            // EXIT Doze Mode
            REG_BIT_CLEAR32(FLEXCAN_MCR(u8HwOffset), FLEXCAN_MCR_DOZE_U32);
        }
    }
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
    if(FLEXCAN_WU_MTC_WTOF_MSK_U32 ==((uint32)REG_READ32(FLEXCAN_CAN_WU_MTC(u8HwOffset)) & FLEXCAN_WU_MTC_WTOF_MSK_U32))
    {
        /* Wake-up by timeout */
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        REG_WRITE32(FLEXCAN_CAN_WU_MTC(u8HwOffset), FLEXCAN_WU_MTC_WTOF_MSK_W1C);
    }
}

Std_ReturnType Can_FlexCan_Enter_DozeMode(const uint8 u8controller)
{
    uint8 u8HwOffset = 0U;
    uint32 u32TotalElapsedTime = 0U;

    /* Variable for return status. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;

    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8controller].u8ControllerOffset;
    #ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return eReturnValue;
    }
    #endif
    /*enable Doze Mode*/
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_20();
    REG_BIT_SET32(FLEXCAN_MCR(u8HwOffset), (uint32)(FLEXCAN_MCR_DOZE_U32));
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_20();

    /*request DOZE mode in chip level*/
    REG_BIT_SET32(SAFETY_ISLAND_GLB_CAN_ADDR32(u8HwOffset), (uint32)(GLB_CAN_SAFETY_IPG_DOZE_GLB_MASK));
    u32TotalElapsedTime =0U;
    while ((FLEXCAN_MCR_LPMACK_U32 != ((uint32)REG_READ32( FLEXCAN_MCR(u8HwOffset)) & FLEXCAN_MCR_LPMACK_U32)) && \
                        (u32TotalElapsedTime < Can_u32TicksDelayDuration))
        {
            #if (CAN_TIMEOUT_AS_LOOP == STD_ON)
            u32TotalElapsedTime++;
            #else
            Mcal_DelayUs(1);
            u32TotalElapsedTime++;
            #endif
        }
        if (u32TotalElapsedTime <= Can_u32TicksDelayDuration)
        {
            eReturnValue = (Std_ReturnType)E_OK;
        }
    return eReturnValue;
}

#endif

#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
/*!
 * @brief Gets the individual FlexCAN Enhanced Rx FIFO flag.
 *
 * @param   base        The FlexCAN base address
 * @param   intFlag     Index of the Enhanced Rx FIFO interrupt flag
 * @return  the individual Enhanced Rx FIFO flag (0 and 1 are the flag value)
 */
static uint8 FlexCAN_GetEnhancedRxFIFOIntStatusFlag(uint8 u8CtrlId, uint8 IntStatusFlag)
{
    uint8 u8HwOffset = 0U;
    uint32 erfsrValue = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    erfsrValue = REG_READ32(FLEXCAN_ERFSR(u8HwOffset));
    return (uint8)((erfsrValue & ((uint32)1U << ((uint8)IntStatusFlag & (uint8)0x1F))) >> ((uint8)IntStatusFlag & (uint8)0x1F));
}

/*!
 * @brief Gets the individual FlexCAN Enhanced Rx FIFO interrupt flag.
 *
 * @param   base        The FlexCAN base address
 * @param   intFlag     Index of the Enhanced Rx FIFO interrupt flag
 * @return  the individual Enhanced Rx FIFO interrupt flag (0 and 1 are the flag value)
 */
static inline uint8 FlexCAN_GetEnhancedRxFIFOIntEnableStatusFlag(uint8 u8CtrlId, uint8 intFlag)
{
    uint8 u8HwOffset = 0U;
    uint32 erfierValue = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    erfierValue = REG_READ32(FLEXCAN_ERFIER(u8HwOffset));
    return (uint8)((erfierValue & ((uint32)1U << ((uint8)intFlag & (uint8)0x1F))) >> ((uint8)intFlag & (uint8)0x1F));
}
/*!
 * @brief Clears the interrupt flag of the Enhanced Rx FIFO.
 *
 * @param   base  The FlexCAN base address
 * @param   intFlag       Index of the Enhanced Rx FIFO interrupt flag
 */
static inline void FlexCAN_ClearEnhancedRxFifoIntStatusFlag(uint8 u8CtrlId, uint32 intFlagShift)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    REG_WRITE32((FLEXCAN_ERFSR(u8HwOffset)),(uint32)1U << intFlagShift);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FLEXCAN_SetEnhancedRxFifoIntAll
 * Description   : Enable/Disable All(Underflow, Overflow, Watermark and frame available)
 *                 interrupts for Enhanced Rx FIFO.
 *
 *END**************************************************************************/
static inline void FlexCAN_SetEnhancedRxFifoIntAll(uint8 u8CtrlId, boolean enable)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    if ((boolean)TRUE == enable)
    {
        REG_WRITE32((FLEXCAN_ERFIER(u8HwOffset)),(uint32)(FLEXCAN_ERXFIFO_ERFIER_ALL_INTERRUPT_MASK));
    }
    else
    {
        REG_WRITE32((FLEXCAN_ERFIER(u8HwOffset)),(uint32)(FLEXCAN_ERXFIFO_ERFIER_NO_INTERRUPT_MASK));
    }
}
#if (FLEXCAN_DMA_ENABLE == STD_ON)
static inline void FlexCAN_SetEnhancedRxFifoDMAInt(uint8 u8CtrlId, boolean enable)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    if ((boolean)TRUE == enable)
    {
        REG_WRITE32((FLEXCAN_ERFIER(u8HwOffset)),(uint32)(FLEXCAN_ERXFIFO_ERFIER_DMA_INTERRUPT_MASK));
    }
    else
    {
        REG_WRITE32((FLEXCAN_ERFIER(u8HwOffset)),(uint32)(FLEXCAN_ERXFIFO_ERFIER_NO_INTERRUPT_MASK));
    }
}
#endif
/*!
 * @brief Checks if Enhanced Rx FIFO is enabled.
 *
 * @param   u8CtrlId     The FlexCAN base address
 * @return  EnhancedRxFifo status (true = enabled / false = disabled)
 */
static inline boolean FlexCAN_IsEnhancedRxFifoEnabled(uint8 u8CtrlId)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    uint32 erfcrValue = REG_READ32(FLEXCAN_ERFCR(u8HwOffset));
    return ((erfcrValue & FLEXCAN_ERXFIFO_ERFCR_ERFEN_MASK_U32) >> FLEXCAN_ERFCR_ERFEN_SHIF_U8) != 0U ? (boolean)TRUE : (boolean)FALSE;
}

#if (FLEXCAN_DMA_ENABLE == STD_ON)
/*!
 * @brief Enables/Disables the DMA support for RxFIFO IN Freeze Mode
 *
 * @param   u8CtrlId  The FlexCAN Controller ID
 * @param   enable Enable/Disable DMA support
 */
static void FlexCAN_SetRxFifoDMA(uint8 u8CtrlId, boolean enable)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    if(Can_FlexCan_GotoFreezeMode(u8HwOffset) == (Std_ReturnType)E_OK)
    {
        if (enable == (boolean)TRUE)
        {
            REG_BIT_SET32(FLEXCAN_MCR(u8HwOffset),FLEXCAN_MCR_DMA_U32);
        }
        else
        {
            REG_BIT_CLEAR32(FLEXCAN_MCR(u8HwOffset),FLEXCAN_MCR_DMA_U32);
        }
    }
    (void)Can_FlexCan_ExitFreezeMode(u8HwOffset);
}
/*!
 * @brief Resets Enhanced Rx FIFO engine and state.
 *
 * @param   u8CtrlId  The FlexCAN Controller ID
 */
static inline void FlexCAN_ClearEnhancedRxFifo(uint8 u8CtrlId)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    REG_BIT_SET32(FLEXCAN_ERFSR(u8HwOffset),FLEXCAN_ERXFIFO_ERFSR_WFLAG_CLEAR_U32);
}

/*!
 * @brief Configure the number of words to transfer for each Enhanced Rx FIFO data element in DMA mode.
 *
 * @param  u8CtrlId  The FlexCAN Controller ID
 * @param   numOfWords   The number of words to transfer
 */
static inline void FlexCAN_ConfigEnhancedRxFifoDMA(uint8 u8CtrlId, uint32 numOfWords)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    REG_RMW32(FLEXCAN_ERFCR(u8HwOffset),FLEXCAN_ERXFIFO_ERFCR_DMALW_MASK_U32,((numOfWords - 1U) << FLEXCAN_ERFCR_DMALW_SHIFT_U8));
}

static inline void Flexcan_Dma_Channel_Req(uint8 u8CtrlId)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;

    switch (u8HwOffset)
    {
    case 0:
        enhanceFifoData[u8CtrlId].u32DmaRxReqId =18U; /*CAN2 request dma ID */
        enhanceFifoData[u8CtrlId].s32DmaRxCh = Dma_ChRequest(18); /*CAN2 request dma channel */
        break;
    case 1:
        enhanceFifoData[u8CtrlId].u32DmaRxReqId =19U; /*CAN3 request dma ID */
        enhanceFifoData[u8CtrlId].s32DmaRxCh = Dma_ChRequest(19); /*CAN3 request dma channel */
        break;
    case 2:
        enhanceFifoData[u8CtrlId].u32DmaRxReqId =20U; /*CAN4 request dma ID */
        enhanceFifoData[u8CtrlId].s32DmaRxCh = Dma_ChRequest(20); /*CAN4 request dma channel */
        break;
    case 3:
        enhanceFifoData[u8CtrlId].u32DmaRxReqId =21U; /*CAN5 request dma ID */
        enhanceFifoData[u8CtrlId].s32DmaRxCh = Dma_ChRequest(21); /*CAN5 request dma channel */
        break;
    case 4:
        enhanceFifoData[u8CtrlId].u32DmaRxReqId =22U; /*CAN6 request dma ID */
        enhanceFifoData[u8CtrlId].s32DmaRxCh = Dma_ChRequest(22); /*CAN6 request dma channel */
        break;
    default:
        break;
    }
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlexCAN_ClearOutputEnhanceFIFO
 * Description   : Clear output of enhance fifo.
 *
 *END**************************************************************************/
static inline void FlexCAN_ClearOutputEnhanceFIFO(uint8 u8CtrlId)
{
    uint8 u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;

    /* If Enhanced Rx FIFO has Pending Request that generated error,
     * the EnhancedRxFIFO need to be empty to activate DMA */

        FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_WATERMARK_SHIFT);
        FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_FRAME_AVAILABLE_SHIFT);
        FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_OVERFLOW_SHIFT);
        FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_UNDERFLOW_SHIFT);
        /* Enter CAN in freeze Mode to allow Enhanced Rx FIFO Clear */
        if ((Std_ReturnType)E_OK == Can_FlexCan_GotoFreezeMode(u8HwOffset))
        {
            FlexCAN_ClearEnhancedRxFifo(u8CtrlId);
        }
        /* Return CAN to normal Mode */
        (void)Can_FlexCan_ExitFreezeMode(u8HwOffset);
}

void FlexCAN_DMAReadEnhancedRxFifo(uint8 u8CtrlId, Flexcan_Ip_MsgBuffType *pMBmessage)
{
    uint32 MbWord;
    uint32 * MsgData_32 = NULL_PTR;
    Can_HwType Mailbox;
    /* Pointer to the received L-PDU. */
    PduInfoType  PduInfoPtr;
    /* Local copy of pointer to the controller descriptor. */
    const Can_MBConfigObjectType* pCanMBConfigObj = NULL_PTR;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    pCanMBConfigObj = &(Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[0]);
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    Can_HwHandleType MB_config_size= (Can_pCurrentConfig->MBConfigContainer.uMessageBufferConfigCount);
    for(uint8 i=0U;i<MB_config_size;i++)
    {
        if((u8CtrlId == pCanMBConfigObj->u8ControllerId ) && (pCanMBConfigObj->Can_BufferType == CAN_RX_ENHANCE_FIFO))
        {
            break;
        }
        pCanMBConfigObj++;
    }

    /* Compute payload size */
    uint8 flexcan_mb_dlc_value = (uint8)(((EnhanceDataDMARecv[u8CtrlId].cs) & FLEXCAN_MBCS_LENGTH_U32) >> FLEXCAN_MBCS_LENGTH_SHIFT_U32);
    uint8 can_real_payload = FlexCAN_ComputePayloadSize(flexcan_mb_dlc_value);

    MsgData_32 = (uint32 *)(pMBmessage->data);
    pMBmessage->dataLen = can_real_payload;
    pMBmessage->cs = EnhanceDataDMARecv[u8CtrlId].cs;

    if ((EnhanceDataDMARecv[u8CtrlId].cs & FLEXCAN_MBCS_IDE_U32) != 0U)
    {
        pMBmessage->msgId = EnhanceDataDMARecv[u8CtrlId].msgId;
        pMBmessage->msgId |= CANID_TYPE_EXTENDED_MASK;
    }
    else
    {
        pMBmessage->msgId = (EnhanceDataDMARecv[u8CtrlId].msgId) >> FLEXCAN_STANDARD_ID_SHIFT_U32;
    }

    /* Get the ID of the message. For CANFD the most significant bit mus tbe set - according to Can_IdType requirement*/
    if ((uint32)0x0U != (EnhanceDataDMARecv[u8CtrlId].cs & (uint32)FLEXCAN_MBCS_EDL_U32))
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        pMBmessage->msgId |= CANID_TYPE_FD_FRAME_MASK;
    }

    if ((EnhanceDataDMARecv[u8CtrlId].cs & FLEXCAN_MBCS_RTR_U32) != 0U)
    {
        can_real_payload = 0U;
    }

    uint8 Idhit_Offset = (can_real_payload >> 2U) + (((can_real_payload % 4U) != 0U) ? 1U : 0U);
    /* Extract the IDHIT */
    if(Idhit_Offset < 16)
    {
        pMBmessage->id_hit = (uint8)(((EnhanceDataDMARecv[u8CtrlId].data[Idhit_Offset *4]) & FLEXCAN_IP_ENHANCED_IDHIT_MASK) >> FLEXCAN_IP_ENHANCED_IDHIT_SHIFT);
    }
    else
    {
        pMBmessage->id_hit = (uint8)(((EnhanceDataDMARecv[u8CtrlId].id_hit) & FLEXCAN_IP_ENHANCED_IDHIT_MASK) >> FLEXCAN_IP_ENHANCED_IDHIT_SHIFT);
    }

#if (FLEXCAN_HR_TIMER == STD_ON)
    /* Extract the Time Stamp */
    if (FLEXCAN_IsHRTimeStampEnabled(u8CtrlId) == (boolean)TRUE)
    {
        Idhit_Offset += 1U;
        pMBmessage->time_stamp = (uint32)(EnhanceDataDMARecv[u8CtrlId].data[Idhit_Offset *4]) | \
                                ((uint32)(EnhanceDataDMARecv[u8CtrlId].data[Idhit_Offset *4 + 1]) << 8U)  | \
                                ((uint32)(EnhanceDataDMARecv[u8CtrlId].data[Idhit_Offset *4 + 2]) << 16U) | \
                                ((uint32)(EnhanceDataDMARecv[u8CtrlId].data[Idhit_Offset *4 + 3]) << 24U);
    }
    else
#endif
    {
        pMBmessage->time_stamp = (uint32)((EnhanceDataDMARecv[u8CtrlId].cs & FLEXCAN_MBCS_TIMESTAMP_U32));
    }
    /* Copy EnhancedRxFIFO data field into user's buffer */
    for (uint8 DataByte = 0U; DataByte < can_real_payload; DataByte += 4U)
    {
        ax_memcpy(&MbWord, &EnhanceDataDMARecv[u8CtrlId].data[DataByte], sizeof(uint32));
        FLEXCAN_IP_SWAP_BYTES_IN_WORD((MbWord), (MsgData_32[DataByte >> 2U]));
    }
    /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
    /* Standard/Extended CAN ID of CAN L-PDU */
    Mailbox.CanId = (Can_IdType)pMBmessage->msgId;
    /* ID of the corresponding Hardware Object Range */
    Mailbox.Hoh =pCanMBConfigObj->u32HWObjID;
    /* ControllerId provided by CanIf clearly identify the corresponding controller */
    Mailbox.ControllerId = u8CtrlId;
    /* length of the SDU in bytes */
    PduInfoPtr.SduLength = can_real_payload;
    /* pointer to the SDU (i.e. payload data) of the PDU */
    /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
    PduInfoPtr.SduDataPtr= pMBmessage->data;
    /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
    CanIf_RxIndication(&Mailbox, &PduInfoPtr);
}

static inline void Flexcan_Dma_Transfer_Done(void *param)
{
    uint8 u8CtrlId = *((uint8 *)param);
    FlexCAN_DMAReadEnhancedRxFifo(u8CtrlId, &EnhanceDataRecv[u8CtrlId]);
    /*next DMA transfer*/
    Dma_ChStartTransfer((const Dma_XferConfig)Flexcan_DmaRxXfer[u8CtrlId], (const Dma_EventsType)Flexcan_DmaRxEvent[u8CtrlId]);
}

static void Flexcan_Dma_Recv_Ready(uint8 u8CtrlId)
{
    if((CanStatic_pControlerDescriptors[u8CtrlId].CanEnhanceFifoUsesDMA) == FALSE)
    {
        return;
    }
    static uint8 controller;
    controller = u8CtrlId;
    uint32 u32Xferlen = 80U; //fix DMALW = 19 , 20 words = 80 bytes
    ax_memset(&EnhanceDataDMARecv[u8CtrlId],0,sizeof(Flexcan_Ip_MsgBuffType));
    uint8 u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    uint32 Enhacne_data_addr = (CAN_GET_BASE_ADDRESS(u8HwOffset)+ (uint32)FLEXCAN_ENHANCED_FIFO_RAM_OFFSET_U32);
    /* Flexcan channel request*/
    Flexcan_Dma_Channel_Req(u8CtrlId);
    /* CAN RX dma config */
    Flexcan_DmaRxXfer[u8CtrlId].req_id =  enhanceFifoData[u8CtrlId].u32DmaRxReqId;
    Flexcan_DmaRxXfer[u8CtrlId].chan_id = enhanceFifoData[u8CtrlId].s32DmaRxCh;
    Flexcan_DmaRxXfer[u8CtrlId].src_addr = Enhacne_data_addr;
    Flexcan_DmaRxXfer[u8CtrlId].dst_addr = (uint32)(&EnhanceDataDMARecv[u8CtrlId]);
    Flexcan_DmaRxXfer[u8CtrlId].xfer_len = u32Xferlen;
    Flexcan_DmaRxXfer[u8CtrlId].src_width = DMA_TR_WIDTH_32BITS;
    Flexcan_DmaRxXfer[u8CtrlId].dst_width = DMA_TR_WIDTH_32BITS;
    Flexcan_DmaRxXfer[u8CtrlId].burst_len = 20; // one burst transfer 32bits
    Flexcan_DmaRxXfer[u8CtrlId].endian = DMA_ENDIAN_DISABLE;
    Flexcan_DmaRxXfer[u8CtrlId].direction = DMA_DEV_TO_MEM;

    Flexcan_DmaRxEvent[u8CtrlId].Dma_Callback = Flexcan_Dma_Transfer_Done;
    Flexcan_DmaRxEvent[u8CtrlId].Dma_Callback_param = &(controller);

    if((CanStatic_pControlerDescriptors[u8CtrlId].CanEnhanceFifoUsesDMA) == TRUE)
    {
        FlexCAN_SetRxFifoDMA(u8CtrlId, TRUE);
    }

    /* start dma transfer */
    Dma_ChStartTransfer((const Dma_XferConfig)Flexcan_DmaRxXfer[u8CtrlId], (const Dma_EventsType)Flexcan_DmaRxEvent[u8CtrlId]);
    enhanceFifoData[u8CtrlId].isDmaBusy = TRUE;
}

static void Flexcan_Dma_Transfer_Stop(uint8 u8CtrlId)
{
    Dma_ChStopTransfer(enhanceFifoData[u8CtrlId].s32DmaRxCh);
    enhanceFifoData[u8CtrlId].isDmaBusy = FALSE;
    FlexCAN_ClearOutputEnhanceFIFO(u8CtrlId);
    FlexCAN_SetRxFifoDMA(u8CtrlId, FALSE);
}

static void Flexcan_Dma_Transfer_Error(uint8 u8CtrlId)
{
    Dma_ChStopTransfer(enhanceFifoData[u8CtrlId].s32DmaRxCh);
    FlexCAN_ClearOutputEnhanceFIFO(u8CtrlId);
    if(NULL_PTR  != CanStatic_pControlerDescriptors[u8CtrlId].Can_FifoDmaError)
    {
        CanStatic_pControlerDescriptors[u8CtrlId].Can_FifoDmaError();
    }
}

#endif

#if (FLEXCAN_HR_TIMER == STD_ON)
/*!
 * @brief Checks if High Resolution Time Stamp is enabled.
 *
 * @param   u8CtrlId     The FlexCAN base address
 * @return  HRTimeStamp status (true = enabled / false = disabled)
 */
static inline boolean FLEXCAN_IsHRTimeStampEnabled(uint8 u8CtrlId)
{
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    uint32 ctrl2val = REG_READ32(FLEXCAN_CTRL2(u8HwOffset));
    return ((((ctrl2val & FLEXCAN_CTRL2_TSTAMPCAP_U32) >> FLEXCAN_CTRL2_TSTAMPCAP_SHIFT_U8) != 0U) ? (boolean)TRUE : (boolean)FALSE);
}

static void FLEXCAN_ConfigHRTimeStamp(uint8 u8CtrlId)
{
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    REG_BIT_SET32(FLEXCAN_CTRL2(u8HwOffset),FLEXCAN_CTRL2_TIMER_SRC_U32); // clock by external timer tick

    REG_RMW32(FLEXCAN_CTRL2(u8HwOffset),(FLEXCAN_CTRL2_MBTSBASE_U32),((uint32)(2U << FLEXCAN_CTRL2_MBTSBASE_SHIFT_U8)));//PRQA S 0499, Message buffer time stamp upper 16 of HR timer

    #ifdef FLEXCAN_HR_TIMER_CAP_POINT_START
    REG_RMW32(FLEXCAN_CTRL2(u8HwOffset),(FLEXCAN_CTRL2_TSTAMPCAP_U32),((uint32)(2U << FLEXCAN_CTRL2_TSTAMPCAP_SHIFT_U8))); // PRQA S 0499; time stamp is captured at the start ofthe CAN frame.
    #elif defined FLEXCAN_HR_TIMER_CAP_POINT_END
    REG_RMW32(FLEXCAN_CTRL2(u8HwOffset),(FLEXCAN_CTRL2_TSTAMPCAP_U32),((uint32)(1U << FLEXCAN_CTRL2_TSTAMPCAP_SHIFT_U8))); // PRQA S 0499; time stamp is captured at the end ofthe CAN frame.
    #elif defined FLEXCAN_HR_TIMER_CAP_POINT_FD
    REG_RMW32(FLEXCAN_CTRL2(u8HwOffset),(FLEXCAN_CTRL2_TSTAMPCAP_U32),((uint32)(3U << FLEXCAN_CTRL2_TSTAMPCAP_SHIFT_U8))); // PRQA S 0499; time stamp is captured at the start of the CAN frame res bit of CANFD frame .
    #else
    REG_RMW32(FLEXCAN_CTRL2(u8HwOffset),(FLEXCAN_CTRL2_TSTAMPCAP_U32),((uint32)(0U << FLEXCAN_CTRL2_TSTAMPCAP_SHIFT_U8)));// PRQA S 0499; time stamp none
    #endif
}

#endif
/*
 * @brief enable Enhance FIfo .
 *
 * @param       u8CtrlId
 * @param       numOfStdIDFilters
 * @param       numOfExtIDFilters
 * @param       numOfWatermark
 * @return  Flexcan_Ip_StatusType
 */
static Flexcan_Ip_StatusType FlexCAN_EnableEnhancedRxFifo(uint8 u8CtrlId,
                                                        uint32 numOfStdIDFilters,
                                                        uint32 numOfExtIDFilters,
                                                        uint32 numOfWatermark)
{
    Flexcan_Ip_StatusType Stat = FLEXCAN_STATUS_SUCCESS;
    uint32 NumOfEnhancedFilters = 0U;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;

        /* NumOfEnhancedFilters equals (numOfStdIDFilters/2) + numOfExtIDFilters - 1u */
        NumOfEnhancedFilters = (numOfStdIDFilters >> 1u) + numOfExtIDFilters - 1u;

        if ((0U == numOfStdIDFilters) && (0U == numOfExtIDFilters))
        {
            Stat = FLEXCAN_STATUS_ERROR;
        }
        /* If the no of Std Filters is odd */
        if (1U == (numOfStdIDFilters & 1U))
        {
             Stat = FLEXCAN_STATUS_ERROR;
        }
        /*Enhanced RX FIFO and Legacy RX FIFO cannot be enabled at the same time.*/
        if (FLEXCAN_MCR_FEN_U32 == (FLEXCAN_MCR(u8HwOffset) & FLEXCAN_MCR_FEN_U32))
        {
            Stat = FLEXCAN_STATUS_ERROR;
        }
        SchM_Enter_Can_CAN_EXCLUSIVE_AREA_14();
        if (FLEXCAN_STATUS_SUCCESS == Stat)
        {
            /* must enter freez mode first*/

            /* Enable Enhanced Rx FIFO */
            REG_BIT_SET32( FLEXCAN_ERFCR(u8HwOffset), FLEXCAN_ERXFIFO_ERFCR_ERFEN_MASK_U32);
            /* Reset Enhanced Rx FIFO engine */
            REG_BIT_SET32( FLEXCAN_ERFSR(u8HwOffset), FLEXCAN_ERXFIFO_ERFSR_WFLAG_CLEAR_U32);
            /* Clear the status bits of the Enhanced RX FIFO */
            REG_BIT_CLEAR32(FLEXCAN_ERFSR(u8HwOffset),  FLEXCAN_ERXFIFO_ERFSR_IFLAG_UNDERFLOW_U32|\
                                                        FLEXCAN_ERXFIFO_ERFSR_IFLAG_OVERFLOW_U32|\
                                                        FLEXCAN_ERXFIFO_ERFSR_IFLAG_WATERMARK_U32|\
                                                        FLEXCAN_ERXFIFO_ERFSR_IFLAG_DATAVAIL_U32);
            /* Set the total number of enhanced Rx FIFO filter elements */
             REG_RMW32( FLEXCAN_ERFCR(u8HwOffset),FLEXCAN_ERXFIFO_ERFCR_NFE_MASK_U32,(NumOfEnhancedFilters << FLEXCAN_ERFCR_NFE_SHIFT_U8));
            /* Set the number of extended ID filter elements */
             REG_RMW32( FLEXCAN_ERFCR(u8HwOffset),FLEXCAN_ERXFIFO_ERFCR_NEXIF_MASK_U32,(numOfExtIDFilters << FLEXCAN_ERFCR_NEXIF_SHIFT_U8));
            /* Set the Enhanced Rx FIFO watermark */
            REG_RMW32( FLEXCAN_ERFCR(u8HwOffset),FLEXCAN_ERXFIFO_ERFCR_ERFWM_MASK_U32,((numOfWatermark-1U) << FLEXCAN_ERFCR_ERFWM_SHIFT_U8));// PRQA S 2985
        }
        SchM_Exit_Can_CAN_EXCLUSIVE_AREA_14();
    return Stat;
}


static void FlexCAN_SetEnhancedRxFifoFilter(uint8 u8CtrlId, const Flexcan_Ip_EnhancedIdTableType * idFilterTable)
{
    /* Set Enhanced RX FIFO ID filter table elements*/
    uint8 u8HwOffset = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;

    uint32 i, j, n, NumOfEnhancedFilter, NumOfExtIDFilter, NumOfStdIDFilter;
    uint32 Val2 = 0U, Val1 = 0U, Val = 0U;

    volatile uint32 * FilterExtIDTable = NULL_PTR;
    volatile uint32 * FilterStdIDTable = NULL_PTR;

    NumOfEnhancedFilter = ((REG_READ32(FLEXCAN_ERFCR(u8HwOffset)) & FLEXCAN_ERXFIFO_ERFCR_NFE_MASK_U32) >> FLEXCAN_ERFCR_NFE_SHIFT_U8);
    NumOfExtIDFilter = ((REG_READ32(FLEXCAN_ERFCR(u8HwOffset)) & FLEXCAN_ERXFIFO_ERFCR_NEXIF_MASK_U32) >> FLEXCAN_ERFCR_NEXIF_SHIFT_U8);
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_15();
    NumOfStdIDFilter = 2U * (NumOfEnhancedFilter - NumOfExtIDFilter + 1U);
    FilterExtIDTable =(volatile uint32 *)FLEXCAN_EFIFO_EXID_FILTER(u8HwOffset);
    FilterStdIDTable = (volatile uint32 *)(FilterExtIDTable + NumOfExtIDFilter * 2U);
    j = 0U;
    n = 0U;

    for (i = 0U; i < (NumOfExtIDFilter + NumOfStdIDFilter); i++)
    {
        if ((idFilterTable[i].isExtendedFrame) == 0U)
        {
            Val = 0U;
            if (idFilterTable[i].rtr2 != 0U)
            {
                Val = FLEXCAN_IP_RX_FIFO_ACCEPT_REMOTE_FRAME << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_STD_RTR2_SHIFT;
            }

            if (idFilterTable[i].rtr1 != 0U)
            {
                Val |= FLEXCAN_IP_RX_FIFO_ACCEPT_REMOTE_FRAME << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_STD_RTR1_SHIFT;
            }

            FilterStdIDTable[j] =
                ((idFilterTable[i].id2 & FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_STD_MASK) << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_STD_SHIFT2) |
                ((idFilterTable[i].id1 & FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_STD_MASK)) | Val;
            switch (idFilterTable[i].filterType)
            {
                case FLEXCAN_IP_ENHANCED_RX_FIFO_ONE_ID_FILTER :
                {
                    FilterStdIDTable[j] |= (uint32)FLEXCAN_IP_ENHANCED_RX_FIFO_ONE_ID_FILTER << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_FSCH_SHIFT;
                }break;

                case FLEXCAN_IP_ENHANCED_RX_FIFO_RANGE_ID_FILTER :
                {
                    FilterStdIDTable[j] |= (uint32)FLEXCAN_IP_ENHANCED_RX_FIFO_RANGE_ID_FILTER << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_FSCH_SHIFT;
                }break;

                case FLEXCAN_IP_ENHANCED_RX_FIFO_TWO_ID_FILTER :
                {
                    FilterStdIDTable[j] |= (uint32)FLEXCAN_IP_ENHANCED_RX_FIFO_TWO_ID_FILTER << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_FSCH_SHIFT;
                }break;
                default:
                /*nothing to do*/
                break;
            }
            j++;
        }
        else
        {
            Val2 = 0U;
            Val1 = 0U;
            if (idFilterTable[i].rtr2 != 0U)
            {
                Val2 = FLEXCAN_IP_RX_FIFO_ACCEPT_REMOTE_FRAME << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_EXT_RTR_SHIFT;
            }

            if (idFilterTable[i].rtr1 != 0U)
            {
                Val1 = FLEXCAN_IP_RX_FIFO_ACCEPT_REMOTE_FRAME << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_EXT_RTR_SHIFT;
            }
            FilterExtIDTable[n] = ((idFilterTable[i].id2 & FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_EXT_MASK) << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_EXT_SHIFT) | Val2; // PRQA S 2985

            FilterExtIDTable[n + 1U] = ((idFilterTable[i].id1 & FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_EXT_MASK) << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_EXT_SHIFT) | Val1;// PRQA S 2985

            switch (idFilterTable[i].filterType)
            {
                case FLEXCAN_IP_ENHANCED_RX_FIFO_ONE_ID_FILTER :
                {
                    FilterExtIDTable[n] |= (uint32)FLEXCAN_IP_ENHANCED_RX_FIFO_ONE_ID_FILTER << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_FSCH_SHIFT;
                }break;
                case FLEXCAN_IP_ENHANCED_RX_FIFO_RANGE_ID_FILTER :
                {
                    FilterExtIDTable[n] |= (uint32)FLEXCAN_IP_ENHANCED_RX_FIFO_RANGE_ID_FILTER << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_FSCH_SHIFT;
                }break;
                case FLEXCAN_IP_ENHANCED_RX_FIFO_TWO_ID_FILTER :
                {
                    FilterExtIDTable[n] |= (uint32)FLEXCAN_IP_ENHANCED_RX_FIFO_TWO_ID_FILTER << FLEXCAN_IP_ENHANCED_RX_FIFO_ID_FILTER_FSCH_SHIFT;
                }break;
                default :
                /*nothing to do*/
                break;
            }
            n = n + 2U;
        }
    }
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_15();
}


static void Can_FlexCan_InitERFiFo(uint8 u8CtrlId, uint8 u8HwOffset)
{
    Flexcan_Ip_StatusType enable_status;
    /* Local copy of pointer to the controller descriptor. */
    Can_PtrControlerDescriptorType pCanControlerDescriptor = NULL_PTR;
    const Can_MBConfigObjectType* pCanMBConfigObj = NULL_PTR;
    Std_ReturnType FreezeModeReturn = E_OK;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    pCanControlerDescriptor = &(Can_pCurrentConfig->ControlerDescriptors[u8CtrlId]);
    pCanMBConfigObj = &(Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[u8CtrlId]);

    FreezeModeReturn = Can_FlexCan_GotoFreezeMode(u8HwOffset);

    if (( CAN_CONTROLLERCONFIG_ERFIFO_U32 == (uint32)(pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_ERFIFO_U32)) && (E_OK ==FreezeModeReturn))
    {
        uint8 u8FilterIdx = 0U;
        Flexcan_Ip_EnhancedIdTableType RxFifoFiltersEnhanced[128]={0};
        #if (FLEXCAN_DMA_ENABLE == STD_ON)
        if((CanStatic_pControlerDescriptors[u8CtrlId].CanEnhanceFifoUsesDMA) == TRUE)
        {
            enable_status = FlexCAN_EnableEnhancedRxFifo(u8CtrlId,
                                                        CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_std_id_filters,
                                                        CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_ext_id_filters,
                                                        1U);/* for dma, each a frame received triger DMA loop */
        }
        else
        #endif
        {
            enable_status = FlexCAN_EnableEnhancedRxFifo(u8CtrlId,
                                                        CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_std_id_filters,
                                                        CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_ext_id_filters,
                                                        CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_watermark);
        }
        #if (FLEXCAN_DMA_ENABLE == STD_ON)
        if((CanStatic_pControlerDescriptors[u8CtrlId].CanEnhanceFifoUsesDMA) == TRUE)
        {
            FlexCAN_ConfigEnhancedRxFifoDMA(u8CtrlId, 20U); /* always transfer 80 bytes (DMALW = 19)*/
        }
        #endif

        #if (FLEXCAN_HR_TIMER == STD_ON)
        if ( CAN_CONTROLLERCONFIG_HR_TIMER_EN_U32 == (uint32)(pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_HR_TIMER_EN_U32))
        {
            FLEXCAN_ConfigHRTimeStamp(u8CtrlId);
        }
        #endif
        if ((CAN_RX_ENHANCE_FIFO == pCanMBConfigObj->Can_BufferType) &&  (enable_status ==FLEXCAN_STATUS_SUCCESS))
        {

            for (u8FilterIdx=0U; u8FilterIdx < pCanMBConfigObj->Can_u8HwFilterCount; u8FilterIdx++)
            {
                if (CAN_MIXED == pCanMBConfigObj->uIdType)
                {
                    /* In MIXED mode, determine isExtendedFrame per filter entry by ID value.
                     * Standard CAN ID range: 0x000 - 0x7FF (11-bit)
                     * Extended CAN ID range: 0x00000000 - 0x1FFFFFFF (29-bit, but > 0x7FF indicates extended) */
                    uint32 u32FilterId = pCanMBConfigObj->Can_pHwFilterConfig[u8FilterIdx].u32TableId & 0x3FFFFFFFU;
                    if (u32FilterId > 0x7FFU)
                    {
                        RxFifoFiltersEnhanced[u8FilterIdx].isExtendedFrame = TRUE;
                    }
                    else
                    {
                        RxFifoFiltersEnhanced[u8FilterIdx].isExtendedFrame = FALSE;
                    }
                }
                else if (CAN_EXTENDED == pCanMBConfigObj->uIdType)
                {
                    RxFifoFiltersEnhanced[u8FilterIdx].isExtendedFrame = TRUE;
                }
                else
                {
                    RxFifoFiltersEnhanced[u8FilterIdx].isExtendedFrame = FALSE;
                }
                /* The first 2 MSB bits are filter type encoding ! */
                if ((uint32)FLEXCAN_IP_ENHANCED_RX_FIFO_TWO_ID_FILTER == ((pCanMBConfigObj->Can_pHwFilterConfig[u8FilterIdx].u32TableId & 0xC0000000U) >> 30U))
                {
                    RxFifoFiltersEnhanced[u8FilterIdx].filterType = FLEXCAN_IP_ENHANCED_RX_FIFO_TWO_ID_FILTER;
                }
                else if ((uint32)FLEXCAN_IP_ENHANCED_RX_FIFO_RANGE_ID_FILTER == ((pCanMBConfigObj->Can_pHwFilterConfig[u8FilterIdx].u32TableId & 0xC0000000U) >> 30U))
                {
                    RxFifoFiltersEnhanced[u8FilterIdx].filterType = FLEXCAN_IP_ENHANCED_RX_FIFO_RANGE_ID_FILTER;
                }
                else
                {
                    RxFifoFiltersEnhanced[u8FilterIdx].filterType = FLEXCAN_IP_ENHANCED_RX_FIFO_ONE_ID_FILTER;
                }
                RxFifoFiltersEnhanced[u8FilterIdx].rtr1 = TRUE;
                RxFifoFiltersEnhanced[u8FilterIdx].rtr2 = FALSE;
                if (FLEXCAN_IP_ENHANCED_RX_FIFO_TWO_ID_FILTER == RxFifoFiltersEnhanced[u8FilterIdx].filterType)
                {
                    RxFifoFiltersEnhanced[u8FilterIdx].rtr1 = FALSE;
                }
                RxFifoFiltersEnhanced[u8FilterIdx].id1 = pCanMBConfigObj->Can_pHwFilterConfig[u8FilterIdx].u32TableFilterMask;
                RxFifoFiltersEnhanced[u8FilterIdx].id2 = pCanMBConfigObj->Can_pHwFilterConfig[u8FilterIdx].u32TableId & 0x3FFFFFFFU;
            }

            (void)FlexCAN_SetEnhancedRxFifoFilter(u8CtrlId, &RxFifoFiltersEnhanced[0]);
            FlexCAN_RX_EnhanceFifo_Data_Init(u8CtrlId);
        }
    }
}


static uint8 FlexCAN_ComputePayloadSize(uint8 dlcValue)
{
    uint8 ret = 8U;

    if (dlcValue <= 8U)
    {
        ret = dlcValue;
    }
#if (CAN_FD_MODE_ENABLE == STD_ON)
    else
    {
        switch (dlcValue)
        {
            case FLEXCAN_IP_DLC_VALUE_12_BYTES:
                ret = 12U;
                break;
            case FLEXCAN_IP_DLC_VALUE_16_BYTES:
                ret = 16U;
                break;
            case FLEXCAN_IP_DLC_VALUE_20_BYTES:
                ret = 20U;
                break;
            case FLEXCAN_IP_DLC_VALUE_24_BYTES:
                ret = 24U;
                break;
            case FLEXCAN_IP_DLC_VALUE_32_BYTES:
                ret = 32U;
                break;
            case FLEXCAN_IP_DLC_VALUE_48_BYTES:
                ret = 48U;
                break;
            case FLEXCAN_IP_DLC_VALUE_64_BYTES:
                ret = 64U;
                break;
            default:
                /* The argument is not a valid DLC size */
                break;
        }
    }
#endif
return ret;
}

static void FlexCAN_ReadEnhancedRxFifo(uint8 u8CtrlId, Flexcan_Ip_MsgBuffType *rxFifo)
{
    uint32 DataByte;
    uint32 * MsgData_32 = NULL_PTR;
    uint8 Idhit_Offset;
    uint32 MbWord;

    Can_HwType Mailbox;
    /* Pointer to the received L-PDU. */
    PduInfoType  PduInfoPtr;
    /* Local copy of pointer to the controller descriptor. */
    const Can_MBConfigObjectType* pCanMBConfigObj = NULL_PTR;
    /* Controller hardware offset on chip. */
    uint8 u8HwOffset = 0U;
    /* Get the hardware offset for this controller. Note that hardware offset may not be the same with the controller index from the 'Can_ControlerDescriptorType' structure. */
    /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
#ifdef FLEXCAN_E_OFFSET
    if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
    {
        return;
    }
#endif
    pCanMBConfigObj = &(Can_pCurrentConfig->MBConfigContainer.pMessageBufferConfigsPtr[0]);
    /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
    Can_HwHandleType MB_config_size= (Can_pCurrentConfig->MBConfigContainer.uMessageBufferConfigCount);
    for(uint8 i=0U;i<MB_config_size;i++)
    {
        if((u8CtrlId == pCanMBConfigObj->u8ControllerId ) && (pCanMBConfigObj->Can_BufferType == CAN_RX_ENHANCE_FIFO))
        {
            break;
        }
        pCanMBConfigObj++;
    }

    volatile const uint32 * Flexcan_Mb = (uint32 *)(CAN_GET_BASE_ADDRESS(u8HwOffset)+ (uint32)FLEXCAN_ENHANCED_FIFO_RAM_OFFSET_U32);
    volatile const uint32 * Flexcan_Mb_Id = &Flexcan_Mb[1];
    volatile const uint32 * Flexcan_Mb_Data_32 = &Flexcan_Mb[2];

    /* Compute payload size */
    uint8 flexcan_mb_dlc_value = (uint8)(((*Flexcan_Mb) & FLEXCAN_MBCS_LENGTH_U32) >> FLEXCAN_MBCS_LENGTH_SHIFT_U32);
    uint8 can_real_payload = FlexCAN_ComputePayloadSize(flexcan_mb_dlc_value);

    MsgData_32 = (uint32 *)(rxFifo->data);
    rxFifo->dataLen = can_real_payload;
    rxFifo->cs = *Flexcan_Mb;

    if ((rxFifo->cs & FLEXCAN_MBCS_IDE_U32) != 0U)
    {
        rxFifo->msgId = *Flexcan_Mb_Id;
        rxFifo->msgId |= CANID_TYPE_EXTENDED_MASK;
    }
    else
    {
        rxFifo->msgId = (*Flexcan_Mb_Id) >> FLEXCAN_STANDARD_ID_SHIFT_U32;
    }

    /* Get the ID of the message. For CANFD the most significant bit mus tbe set - according to Can_IdType requirement*/
    if ((uint32)0x0U != (rxFifo->cs & (uint32)FLEXCAN_MBCS_EDL_U32))
    {
        /* @violates @ref Can_Flexcan_c_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
        /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
        /* @violates @ref Can_Flexcan_c_REF_6 Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used */
        rxFifo->msgId |= CANID_TYPE_FD_FRAME_MASK;
    }

    if ((rxFifo->cs & FLEXCAN_MBCS_RTR_U32) != 0U)
    {
        can_real_payload = 0U;
    }

    Idhit_Offset = (can_real_payload >> 2U) + (((can_real_payload % 4U) != 0U) ? 1U : 0U);
    /* Extract the IDHIT */
    rxFifo->id_hit = (uint8)(((Flexcan_Mb_Data_32[Idhit_Offset]) & FLEXCAN_IP_ENHANCED_IDHIT_MASK) >> FLEXCAN_IP_ENHANCED_IDHIT_SHIFT);
#if (FLEXCAN_HR_TIMER == STD_ON)
    /* Extract the Time Stamp */
    if (FLEXCAN_IsHRTimeStampEnabled(u8CtrlId) == (boolean)TRUE)
    {
        rxFifo->time_stamp = (uint32)(Flexcan_Mb_Data_32[Idhit_Offset + 1U]);
    }
    else
#endif
    {
        rxFifo->time_stamp = (uint32)((rxFifo->cs & FLEXCAN_MBCS_TIMESTAMP_U32));
    }
    /* Copy EnhancedRxFIFO data field into user's buffer */
    for (DataByte = 0U; DataByte < can_real_payload; DataByte += 4U)
    {
        MbWord = Flexcan_Mb_Data_32[DataByte >> 2U];
        FLEXCAN_IP_SWAP_BYTES_IN_WORD((MbWord), (MsgData_32[DataByte >> 2U]));
    }

        /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
        /* Standard/Extended CAN ID of CAN L-PDU */
        Mailbox.CanId = (Can_IdType)rxFifo->msgId;
        /* ID of the corresponding Hardware Object Range */
        Mailbox.Hoh = (Can_HwHandleType)pCanMBConfigObj->u32HWObjID;
        /* ControllerId provided by CanIf clearly identify the corresponding controller */
        Mailbox.ControllerId = u8CtrlId;
        /* length of the SDU in bytes */
        PduInfoPtr.SduLength = can_real_payload;
        /* pointer to the SDU (i.e. payload data) of the PDU */
         /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
        PduInfoPtr.SduDataPtr= rxFifo->data;
         /* @violates @ref Can_Flexcan_c_REF_4 Violates MISRA 2004 Required Rule 1.2, Taking address of near auto variable */
        CanIf_RxIndication(&Mailbox, &PduInfoPtr);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FLEXCAN_IRQHandlerEnhancedRxFIFO
 * Description   : Process IRQHandler in case of Enhanced RxFIFO mode selection for CAN interface.
 *
 * Implements    : FLEXCAN_IRQHandlerEnyhancedRxFIFO_Activity
 *END**************************************************************************/
static void FlexCAN_IRQHandlerEnhancedRxFIFO(uint8 u8CtrlId, uint32 intType)
{
    static Flexcan_Ip_MsgBuffType data;
    uint32 frame_Cnt = 0U;
    uint8 u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    uint8 frame_Available = 0U;
    switch (intType)
    {
        case FLEXCAN_ENHANCED_RXFIFO_FRAME_AVAILABLE_SHIFT:
        if(FLEXCAN_MB_RX_BUSY == enhanceFifoData[u8CtrlId].MBhandle.state)
        {
            if (NULL_PTR == enhanceFifoData[u8CtrlId].MBhandle.pMBmessage)
            {
                enhanceFifoData[u8CtrlId].MBhandle.pMBmessage = &data;
            }
            do
            {
                frame_Available = (uint8)(REG_READ32(FLEXCAN_ERFSR(u8HwOffset)) & FLEXCAN_ERXFIFO_ERFSR_RMASK_NUM_MESSAGE_U32);
                if (frame_Available > 0U)
                {
                    FlexCAN_ReadEnhancedRxFifo(u8CtrlId, enhanceFifoData[u8CtrlId].MBhandle.pMBmessage);
                    // clear data available flag know one frame is read
                    REG_BIT_SET32(FLEXCAN_ERFSR(u8HwOffset), FLEXCAN_ERXFIFO_ERFSR_IFLAG_DATAVAIL_U32);
                }
            } while (frame_Available > 0U);
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_WATERMARK_SHIFT);
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_OVERFLOW_SHIFT);
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_UNDERFLOW_SHIFT);
        }
        else
        {
            /*do noting*/
        }
            break;
        case FLEXCAN_ENHANCED_RXFIFO_WATERMARK_SHIFT:
            frame_Available = (uint8)(REG_READ32(FLEXCAN_ERFSR(u8HwOffset)) & FLEXCAN_ERXFIFO_ERFSR_RMASK_NUM_MESSAGE_U32);
            if((frame_Available) % (CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_watermark) == 0U)
            {
                frame_Cnt = CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_watermark;
            }
            else
            {
                if(frame_Available > (CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_watermark))
                {
                    frame_Cnt = CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_watermark;
                }
                else
                {
                    frame_Cnt = (frame_Available) % (CanStatic_pControlerDescriptors[u8CtrlId].num_enhanced_watermark);
                }
            }
            for (uint8 i = 0; i < frame_Cnt; i++)
            {
                /* Get Enhanced RX FIFO field values */
                FlexCAN_ReadEnhancedRxFifo(u8CtrlId, enhanceFifoData[u8CtrlId].MBhandle.pMBmessage);
                // clear data available flag konw one frame is read
                REG_BIT_SET32(FLEXCAN_ERFSR(u8HwOffset),FLEXCAN_ERXFIFO_ERFSR_IFLAG_DATAVAIL_U32);
            }
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, intType);
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_FRAME_AVAILABLE_SHIFT);
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_OVERFLOW_SHIFT);
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_UNDERFLOW_SHIFT);
            break;
        case FLEXCAN_ENHANCED_RXFIFO_OVERFLOW_SHIFT:
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, intType);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            #if (FLEXCAN_DMA_ENABLE == STD_ON)
            if((CanStatic_pControlerDescriptors[u8CtrlId].CanEnhanceFifoUsesDMA) == (boolean)TRUE)
            {
                Flexcan_Dma_Transfer_Error(u8CtrlId);
            }
            else
            {
            #endif
            if ( NULL_PTR != Can_Config.ControlerDescriptors[u8CtrlId].Can_pEnhanceFiFoOvfNotif)
            {
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_Config.ControlerDescriptors[u8CtrlId].Can_pEnhanceFiFoOvfNotif();
            }
            #if (FLEXCAN_DMA_ENABLE == STD_ON)
            }
            #endif
            break;
        case FLEXCAN_ENHANCED_RXFIFO_UNDERFLOW_SHIFT:
            FlexCAN_ClearEnhancedRxFifoIntStatusFlag(u8CtrlId, intType);
            break;
        default:
            /* Do Nothing */
            break;
    }
}

void FlexCAN_ProcessIRQHandlerEnhancedRxFIFO(uint8 u8CtrlId)
{
    uint8 u32intType = 0U;
    Can_PtrControlerDescriptorType pCanControlerDescriptor = NULL_PTR;
    pCanControlerDescriptor = &(Can_pCurrentConfig->ControlerDescriptors[u8CtrlId]);
    if ( (CAN_CONTROLLERCONFIG_ERFIFO_U32 != (pCanControlerDescriptor->u32Options & CAN_CONTROLLERCONFIG_ERFIFO_U32)))
    {
        return;
    }
    /* Get the interrupts that are enabled and ready */
    for (u32intType = FLEXCAN_ENHANCED_RXFIFO_UNDERFLOW_SHIFT; u32intType >= FLEXCAN_ENHANCED_RXFIFO_FRAME_AVAILABLE_SHIFT; u32intType--)
    {
        if ((uint8)0U != FlexCAN_GetEnhancedRxFIFOIntStatusFlag(u8CtrlId, u32intType))
        {
            if ((uint8)0U != FlexCAN_GetEnhancedRxFIFOIntEnableStatusFlag(u8CtrlId, u32intType))
            {
                FlexCAN_IRQHandlerEnhancedRxFIFO(u8CtrlId, u32intType);
            }
        }
    }
}
#if (CAN_RXPOLL_SUPPORTED == STD_ON)
/* implements FlexCAN_Start_RX_EnhanceFifo_Data for CANFD RX Polling mode */
static Flexcan_Ip_StatusType FlexCAN_RX_EnhanceFifo_Data_Read_Polling(uint8 u8CtrlId)
{
    Flexcan_Ip_StatusType Ret = FLEXCAN_STATUS_SUCCESS;
    if (((boolean)TRUE== enhanceFifoData[u8CtrlId].RxEnhanceFifoUsed) && ((boolean)TRUE == (enhanceFifoData[u8CtrlId].MBhandle.isPolling)))
    {
        #if (FLEXCAN_DMA_ENABLE == STD_ON)
        if (enhanceFifoData[u8CtrlId].EnhanceFifoDmaEnable == TRUE)
        {
            return FLEXCAN_STATUS_SUCCESS;
        }
        #endif

        if(FLEXCAN_MB_RX_BUSY == enhanceFifoData[u8CtrlId].MBhandle.state)
        {
            Ret = FLEXCAN_STATUS_BUSY;
            return Ret;
        }
        uint8 u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
        #ifdef FLEXCAN_E_OFFSET
        if ((u8HwOffset == FLEXCAN_E_OFFSET) && (IS_CAN6_AVAILABLE() == (boolean)FALSE))
        {
            return FLEXCAN_STATUS_ERROR;
        }
        #endif
        if (TRUE == FlexCAN_IsEnhancedRxFifoEnabled(u8CtrlId))
        {
            ax_memset(&EnhanceDataRecv[u8CtrlId], 0, sizeof(Flexcan_Ip_MsgBuffType));
            enhanceFifoData[u8CtrlId].MBhandle.state = FLEXCAN_MB_RX_BUSY;
            if (FlexCAN_GetEnhancedRxFIFOIntStatusFlag(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_FRAME_AVAILABLE_SHIFT) != 0U)
            {
                FlexCAN_IRQHandlerEnhancedRxFIFO(u8CtrlId, FLEXCAN_ENHANCED_RXFIFO_FRAME_AVAILABLE_SHIFT);
            }
            enhanceFifoData[u8CtrlId].MBhandle.state = FLEXCAN_MB_IDLE;
        }
    }
    return Ret;
}
#endif /* (CAN_RXPOLL_SUPPORTED == STD_ON) */
static void FlexCAN_RX_EnhanceFifo_Data_Init(uint8 u8CtrlId)
{
    if ((boolean)TRUE == FlexCAN_IsEnhancedRxFifoEnabled(u8CtrlId))
    {
        enhanceFifoData[u8CtrlId].RxEnhanceFifoUsed = (boolean)TRUE;
        enhanceFifoData[u8CtrlId].MBhandle.state = FLEXCAN_MB_IDLE;
        enhanceFifoData[u8CtrlId].MBhandle.pMBmessage = &EnhanceDataRecv[u8CtrlId];
        #if (FLEXCAN_DMA_ENABLE == STD_ON)
        if((CanStatic_pControlerDescriptors[u8CtrlId].CanEnhanceFifoUsesDMA) == TRUE)
        {
            enhanceFifoData[u8CtrlId].EnhanceFifoDmaEnable =TRUE; // ENHANCE FIFO DMA
            enhanceFifoData[u8CtrlId].isDmaBusy = FALSE;
        }
        else
        {
            enhanceFifoData[u8CtrlId].EnhanceFifoDmaEnable =FALSE; // ENHANCE FIFO NO DMA
            enhanceFifoData[u8CtrlId].isDmaBusy = FALSE;
        }
        #endif
        if(((Can_Config.ControlerDescriptors[u8CtrlId].u32Options) & CAN_CONTROLLERCONFIG_RXINT_EN_U32) != 0U)
        {
            enhanceFifoData[u8CtrlId].MBhandle.isPolling =FALSE; // ENHANCE FIFO INTERRPUT or DMA Set TRUE when using DMA
        }
        else
        {
            enhanceFifoData[u8CtrlId].MBhandle.isPolling =TRUE; // ENHANCE FIFO POLLING
            SchM_Enter_Can_CAN_EXCLUSIVE_AREA_19();
            FlexCAN_SetEnhancedRxFifoIntAll(u8CtrlId,FALSE);
            SchM_Exit_Can_CAN_EXCLUSIVE_AREA_19();
        }
    }
}

#endif /* (CAN_ENHANCE_FIFO_ENABLE == STD_ON) */

uint8 Can_FlexCan_GetControllerTxErrorCounter(uint8 u8CtrlId)
{
    uint8 u8TxErrCounter = 0U;
    uint32 u32TempVar = 0U;
    uint8 u8HwOffset = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_16();
    u32TempVar = REG_READ32(FLEXCAN_ECR(u8HwOffset));
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_16();
    u8TxErrCounter = (uint8)((u32TempVar & FLEXCAN_ECR_TXERRCNT_MASK_U32));
    return u8TxErrCounter;
}

uint8 Can_FlexCan_GetControllerRxErrorCounter(uint8 u8CtrlId)
{
    uint8 u8RxErrCounter = 0U;
    uint32 u32TempVar = 0U;
    uint8 u8HwOffset = 0U;
    u8HwOffset = CanStatic_pControlerDescriptors[u8CtrlId].u8ControllerOffset;
    SchM_Enter_Can_CAN_EXCLUSIVE_AREA_17();
    u32TempVar = REG_READ32(FLEXCAN_ECR(u8HwOffset));
    SchM_Exit_Can_CAN_EXCLUSIVE_AREA_17();
    u8RxErrCounter = (uint8)((u32TempVar & FLEXCAN_ECR_RXERRCNT_MASK_U32) >> FLEXCAN_ECR_RXERRCNT_SHIFT);
    return u8RxErrCounter;
}
/* PRQA S 0404,2985 -- */
#define CAN_STOP_SEC_CODE
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */

#include "Can_MemMap.h"

#ifdef __cplusplus
}


#endif

/** @} */
