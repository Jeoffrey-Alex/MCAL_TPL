/**
*   @file    Can_Demo.c
*   @implements     Can_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup CAN_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "Can.h"
#include "Can_Cfg.h"
#include "Can_Demo.h"
#include "Std_Types.h"
#include "McalLib.h"
#include "Mcu.h"
#include "ComStack_Types.h"
#include "Can_GeneralTypes.h"
#include "CanIf_Cbk.h"
#include "Can_Irq.h"
#include "Irq.h"
#include "CanTrcv_TJA1145.h"
#include "CanTrcv_TJA1145_Cfg.h"
#if (FLEXCAN_DMA_ENABLE == STD_ON)
#include "Dma.h"
#include "Dma_Irq.h"
#endif
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#ifdef CAN_FCB_INDEX
uint8 Can_au8Sdu8bytes_CAN3[8U] = {0x21U, 0x32U, 0x43U, 0x54U, 0x65U, 0x76U, 0x87U, 0x98U};
#endif

#ifdef CAN_FCC_INDEX
uint8 Can_au8Sdu8bytes_CAN4[8U] = {0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U, 0x08U};
#endif

#ifdef CAN_FCA_INDEX
uint8 Can_au8Sdu64bytes_CAN2[64U] = {
    0x10U, 0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U,
    0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU,
    0x20U, 0x21U, 0x22U, 0x23U, 0x24U, 0x25U, 0x26U, 0x27U,
    0x28U, 0x29U, 0x2AU, 0x2BU, 0x2CU, 0x2DU, 0x2EU, 0x2FU,
    0x30U, 0x31U, 0x32U, 0x33U, 0x34U, 0x35U, 0x36U, 0x37U,
    0x38U, 0x39U, 0x3AU, 0x3BU, 0x3CU, 0x3DU, 0x3EU, 0x3FU,
    0x40U, 0x41U, 0x42U, 0x43U, 0x44U, 0x45U, 0x46U, 0x47U,
    0x48U, 0x49U, 0x4AU, 0x4BU, 0x4CU, 0x4DU, 0x4EU, 0x4FU
};
#endif

#ifdef CAN_FCE_INDEX
uint8 Can_au8Sdu64bytes_CAN6[64U] = {
    0x50U, 0x51U, 0x52U, 0x53U, 0x54U, 0x55U, 0x56U, 0x57U,
    0x58U, 0x59U, 0x5AU, 0x5BU, 0x5CU, 0x5DU, 0x5EU, 0x5FU,
    0x60U, 0x61U, 0x62U, 0x63U, 0x64U, 0x65U, 0x66U, 0x67U,
    0x68U, 0x69U, 0x6AU, 0x6BU, 0x6CU, 0x6DU, 0x6EU, 0x6FU,
    0x70U, 0x71U, 0x72U, 0x73U, 0x74U, 0x75U, 0x76U, 0x77U,
    0x78U, 0x79U, 0x7AU, 0x7BU, 0x7CU, 0x7DU, 0x7EU, 0x7FU,
    0x80U, 0x81U, 0x82U, 0x83U, 0x84U, 0x85U, 0x86U, 0x87U,
    0x88U, 0x89U, 0x8AU, 0x8BU, 0x8CU, 0x8DU, 0x8EU, 0x8FU
};
#endif

#ifdef CAN_FCD_INDEX
uint8 Can_au8Sdu64bytes_CAN5[64U] = {
    0x90U, 0x91U, 0x92U, 0x93U, 0x94U, 0x95U, 0x96U, 0x97U,
    0x98U, 0x99U, 0x9AU, 0x9BU, 0x9CU, 0x9DU, 0x9EU, 0x9FU,
    0xA0U, 0xA1U, 0xA2U, 0xA3U, 0xA4U, 0xA5U, 0xA6U, 0xA7U,
    0xA8U, 0xA9U, 0xAAU, 0xABU, 0xACU, 0xADU, 0xAEU, 0xAFU,
    0xB0U, 0xB1U, 0xB2U, 0xB3U, 0xB4U, 0xB5U, 0xB6U, 0xB7U,
    0xB8U, 0xB9U, 0xBAU, 0xBBU, 0xBCU, 0xBDU, 0xBEU, 0xBFU,
    0xC0U, 0xC1U, 0xC2U, 0xC3U, 0xC4U, 0xC5U, 0xC6U, 0xC7U,
    0xC8U, 0xC9U, 0xCAU, 0xCBU, 0xCCU, 0xCDU, 0xCEU, 0xCFU
};
#endif
/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
extern my_test_CAN_data_info_t my_test_CAN_data_info;
#if (STD_ON == CAN_FD_MODE_ENABLE)
extern my_test_CANFD_data_info_t my_test_CANFD_data_info;
#endif

#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
extern FlexCan_RX_EnhanceFifo_HandleType enhanceFifoData[CAN_MAXCTRL_CONFIGURED];
#endif


/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
#if (CAN2_CANFD_SPI_PHY_TEST == STD_ON)
Std_ReturnType CAN_TRCV_TJA1145_Init_Sta = E_NOT_OK;
#endif
/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#ifdef AUTOSAR_OS_NOT_USED
#if ((CAN_ERROR_NOTIFICATION_ENABLE == STD_ON) || (CAN_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_TX_RX_INTR_SUPPORTED == STD_ON) || (CAN_PUBLIC_ICOM_SUPPORT == STD_ON))
#ifdef CAN_FCA_INDEX
extern ISR(Can_Isr_A);
#endif
#ifdef CAN_FCB_INDEX
extern ISR(Can_Isr_B);
#endif
#ifdef CAN_FCC_INDEX
extern ISR(Can_Isr_C);
#endif
#ifdef CAN_FCD_INDEX
extern ISR(Can_Isr_D);
#endif
#ifdef CAN_FCE_INDEX
extern ISR(Can_Isr_E);
#endif
#endif
#endif

static void Can_CreatePduInfo(Can_PduType* pPduInfo,Can_IdType id, PduIdType swPduHandle, uint8 length, uint8* sdu,boolean bFDFrmae)
{
    if(bFDFrmae == (boolean)TRUE)
    {
        pPduInfo->id = id | CANID_TYPE_FD_FRAME_MASK;
    }
    else
    {
        pPduInfo->id = id;
    }

    pPduInfo->swPduHandle = swPduHandle;
    pPduInfo->length = length;
    pPduInfo->sdu = sdu;

}
/* user define interrupt */
void CAN5_Err_Indi(uint8 can_index,uint32 can_err_sta)
{
    (void)can_index;
    (void)can_err_sta;
    #ifdef CAN_DEBUG
    printf("CAN5 index %d Error occur ESR1 state:0x%x\r\n",can_index,can_err_sta);
    #endif
}

void CAN5_FD_Err_Indi(uint8 can_index,uint32 can_err_sta)
{
    (void)can_index;
    (void)can_err_sta;
    #ifdef CAN_DEBUG
    printf("CAN5 index %d FD Error occur ESR1 state:0x%x\r\n",can_index,can_err_sta);
    #endif
}

void Can6_Err_Indi(uint8 can_index,uint32 can_err_sta)
{
    (void)can_index;
    (void)can_err_sta;
    #ifdef CAN_DEBUG
    printf("CAN6 index %d Error occur ESR1 state:0x%x\r\n",can_index,can_err_sta);
    #endif
}

void Can6_FD_Err_Indi(uint8 can_index,uint32 can_err_sta)
{
    (void)can_index;
    (void)can_err_sta;
    #ifdef CAN_DEBUG
    printf("CAN6 index %d FD Error occur ESR1 state:0x%x\r\n",can_index,can_err_sta);
    #endif
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

void CAN_Demo(void)
{
    CanIf_bTxFlag = FALSE;
    CanIf_bRxFlag = FALSE;

#ifdef  AUTOSAR_OS_NOT_USED
    #if ((CAN_ERROR_NOTIFICATION_ENABLE == STD_ON) || (CAN_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_TX_RX_INTR_SUPPORTED == STD_ON))
        #ifdef CAN_FCA_INDEX
        Irq_Request(IRQ_NUM_SAFETY_CAN_2, Can_Isr_A);
        Irq_Enable(IRQ_NUM_SAFETY_CAN_2);
        #endif

        #ifdef CAN_FCB_INDEX
        Irq_Request(IRQ_NUM_SAFETY_CAN_3, Can_Isr_B);
        Irq_Enable(IRQ_NUM_SAFETY_CAN_3);
        #endif

        #ifdef CAN_FCC_INDEX
        Irq_Request(IRQ_NUM_SAFETY_CAN_4, Can_Isr_C);
        Irq_Enable(IRQ_NUM_SAFETY_CAN_4);
        #endif

        #ifdef CAN_FCD_INDEX
        Irq_Request(IRQ_NUM_SAFETY_CAN_5, Can_Isr_D);
        Irq_Enable(IRQ_NUM_SAFETY_CAN_5);
        #endif

        #ifdef CAN_FCE_INDEX
        Irq_Request(IRQ_NUM_SAFETY_CAN_6, Can_Isr_E);
        Irq_Enable(IRQ_NUM_SAFETY_CAN_6);
        #endif
    #endif

    #if (FLEXCAN_DMA_ENABLE == STD_ON)
    Irq_Request(IRQ_NUM_SAFETY_DMA_PER, Dma_Isr);
    Irq_Enable(IRQ_NUM_SAFETY_DMA_PER);
    #endif
#endif
    #if (CAN_VERSION_INFO_API == STD_ON)
    Std_VersionInfoType Can_Version;
    Can_GetVersionInfo(&Can_Version);
    printf("CAN vendor Id is:%d, CAN id is:%d, major version is:%d, minor version is:%d, patch version is:%d.\r\n",
           Can_Version.vendorID, Can_Version.moduleID, Can_Version.sw_major_version, Can_Version.sw_minor_version, Can_Version.sw_patch_version);
    #endif

    #if (CAN2_CANFD_SPI_PHY_TEST == STD_ON)
	Std_ReturnType Init_Ret;
	Init_Ret = CanTrcv_Tja1145_Init();

	if(E_OK == Init_Ret) {
		CAN_TRCV_TJA1145_Init_Sta = E_OK;
		#ifdef CAN_DEBUG
		printf("Tja1145 init success,TJA1145 STA: %d\r\n",CAN_TRCV_TJA1145_Init_Sta);
		#endif
	} else {
		CAN_TRCV_TJA1145_Init_Sta = E_NOT_OK;
		#ifdef CAN_DEBUG
		printf("Tja1145 init failed,TJA1145 STA: %d\r\n",CAN_TRCV_TJA1145_Init_Sta);
		#endif
	}

	#endif

    #if (CAN2_CANFD_SPI_PHY_TEST   == STD_ON)
    static  Can_PduType Can_PduInfo_64bytes_CAN2;
    #endif

    #if (CAN3_CAN4_CAN_LOOP_TEST == STD_ON)
    static  Can_PduType Can_PduInfo_8Bytes_CAN3;
    static  Can_PduType Can_PduInfo_8Bytes_CAN4;
    #endif

    #if ((CAN5_CAN6_CANFD_LOOP_TEST == STD_ON) || (CAN_EVB_CAN5FD_TEST == STD_ON))
    static  Can_PduType Can_PduInfo_64Bytes_CAN5;
    #endif

    #if (CAN5_CAN6_CANFD_LOOP_TEST == STD_ON)
    static  Can_PduType Can_PduInfo_64bytes_CAN6;
    #endif

    #if (CAN2_CANFD_SPI_PHY_TEST   == STD_ON)
    if(CAN_TRCV_TJA1145_Init_Sta == E_OK)
    {
        Can_CreatePduInfo(&Can_PduInfo_64bytes_CAN2,0x210, 1U, 64U, Can_au8Sdu64bytes_CAN2,TRUE); // CAN_A
    }
    #endif

    #if (CAN3_CAN4_CAN_LOOP_TEST == STD_ON)
	/* Can_CreatePduInfo(id, swPduHandle,length, sdu) */
    Can_CreatePduInfo(&Can_PduInfo_8Bytes_CAN3,0x130, 0U, 8U, Can_au8Sdu8bytes_CAN3,FALSE);// CAN_B
    Can_CreatePduInfo(&Can_PduInfo_8Bytes_CAN4,0x140, 0U, 8U, Can_au8Sdu8bytes_CAN4,FALSE); // CAN_C
    #endif

    #if ((CAN5_CAN6_CANFD_LOOP_TEST == STD_ON) || (CAN_EVB_CAN5FD_TEST == STD_ON))
    Can_CreatePduInfo(&Can_PduInfo_64Bytes_CAN5,0x510, 1U, 64U, Can_au8Sdu64bytes_CAN5,TRUE); // CAN_D
    #endif

    #if (CAN5_CAN6_CANFD_LOOP_TEST == STD_ON)
    Can_CreatePduInfo(&Can_PduInfo_64bytes_CAN6,0x610, 1U, 64U, Can_au8Sdu64bytes_CAN6,TRUE); // CAN_E
    #endif

	/* Initilize Can driver */
    #if (CAN_PRECOMPILE_SUPPORT == STD_ON)
        Can_Init(NULL_PTR);
    #else
        Can_Init (&Can_Config);
    #endif
    #if (FLEXCAN_DMA_ENABLE == STD_ON)
	Dma_Init(NULL_PTR);
    #endif
    /* CAN A */
    #if (CAN2_CANFD_SPI_PHY_TEST  == STD_ON)
    if(CAN_TRCV_TJA1145_Init_Sta == E_OK)
    {
        Can_SetControllerMode(CanConf_CanController_CanController_2, CAN_CS_STARTED);
    }
    #endif

    #if (CAN3_CAN4_CAN_LOOP_TEST == STD_ON)
    /* CAN B */
    Can_SetControllerMode(CanConf_CanController_CanController_3, CAN_CS_STARTED);
    /* CAN C */
    Can_SetControllerMode(CanConf_CanController_CanController_4, CAN_CS_STARTED);
    #endif

    /* CAN E */
    #if (CAN5_CAN6_CANFD_LOOP_TEST == STD_ON)
    Can_SetControllerMode(CanConf_CanController_CanController_6, CAN_CS_STARTED);
    #endif
    /* CAN D */
    #if (CAN5_CAN6_CANFD_LOOP_TEST == STD_ON)
    Can_SetControllerMode(CanConf_CanController_CanController_5, CAN_CS_STARTED);
    #endif

    #if (CAN_EVB_CAN5FD_TEST == STD_ON)
    #if (CAN_SET_BAUDRATE_API == STD_ON)
    (void)Can_SetBaudrate(CanConf_CanController_CanController_5,1);
    #endif
    Can_SetControllerMode(CanConf_CanController_CanController_5, CAN_CS_STARTED);
    #endif

    uint32 u8TimeOut = 100U;
    #if (CAN2_CANFD_SPI_PHY_TEST == STD_ON)
    /* CAN2: CANFD TX MB ,TX ID 0X210, CANFD RX MB  individual filter ID 0x300~0x37F*/
    if(CAN_TRCV_TJA1145_Init_Sta == E_OK)
    {
        uint16 count_CAN2 = 2U;
        while (count_CAN2--)
        {
            u8TimeOut = 100U;
            if((Can_Write(CanHardwareObject_5, &Can_PduInfo_64bytes_CAN2) == E_OK))
            {
                CanIf_bTxFlag = FALSE;
                while((!CanIf_bTxFlag) && (u8TimeOut != 0U))
                {
                    Mcal_DelayUs(100U);
                    u8TimeOut--;
                }
                if(u8TimeOut == 0U)
                {
                    CanIf_bRxFlag =FALSE;
                    CanIf_bTxFlag =FALSE;
                    printf("M57TEST-SAFETY-CAN-0000 Test %s\n","Fail");
                    break;
                }
                if((CanIf_bTxFlag) && (u8TimeOut != 0U))
                {
                    CanIf_bTxFlag =FALSE;
                    #ifdef CAN_DEBUG
                    printf("CAN 2 send frame CAN ID: %x \n",Can_PduInfo_64bytes_CAN2.id);
                    #endif
                    printf("M57TEST-SAFETY-CAN-0000 Test %s\n","Success");
                }
                Mcal_DelayMs(5U);
                if((CanIf_bRxFlag) && (u8TimeOut != 0U))
                {
                    CanIf_bRxFlag =FALSE;
                    #ifdef CAN_DEBUG
                    printf("CAN2 receive CAN message ID: %x \n",my_test_CANFD_data_info.ID);
                    #endif
                }
                Can_PduInfo_64bytes_CAN2.id++;
                Can_PduInfo_64bytes_CAN2.id |= CANID_TYPE_FD_FRAME_MASK;
                if(Can_PduInfo_64bytes_CAN2.id == ((uint32)0x21A | CANID_TYPE_FD_FRAME_MASK))
                {
                    Can_PduInfo_64bytes_CAN2.id = ((uint32)0x210 | CANID_TYPE_FD_FRAME_MASK);
                }
            }
        }
    }
    #endif

    /* CAN 3 TX MB, RX MB interrupt mode
       CAN 4 TX MB, RX Legecy FIFO , poll mode
       CAN 3 <-> CAN4 loop test case
    */
    #if (CAN3_CAN4_CAN_LOOP_TEST == STD_ON)
        /*CAN3 : CAN3 TX MB ID 0X130 ,RX MB filter ID: 0x138 ~ 0x13f,TX/RX interupt mode*/
        if((Can_Write(CanHardwareObject_7, &Can_PduInfo_8Bytes_CAN3) == E_OK))
        {
            while((!CanIf_bTxFlag) && (u8TimeOut != 0U))
            {
                Mcal_DelayUs(100U);
                u8TimeOut--;
            }
            if(u8TimeOut == 0U)
            {
                CanIf_bRxFlag =FALSE;
                CanIf_bTxFlag =FALSE;
                printf("M57TEST-SAFETY-CAN-0001 Test %s\n","Fail");
            }
            if((CanIf_bTxFlag) && (u8TimeOut != 0U))
            {
                #ifdef CAN_DEBUG
                printf("CAN3 send frame CAN ID: %x \n",Can_PduInfo_8Bytes_CAN3.id);
                #endif
                printf("M57TEST-SAFETY-CAN-0001 Test %s\n","Success");
            }
        }
        /*CAN 3 -> CAN4 */
        u8TimeOut = 100U;
        Can_PduInfo_8Bytes_CAN3.id = 0x149;
        if((Can_Write(CanHardwareObject_7, &Can_PduInfo_8Bytes_CAN3) == E_OK))
        {
            while((!CanIf_bTxFlag) && (u8TimeOut != 0U))
            {
                Mcal_DelayUs(100U);
                u8TimeOut--;
            }
            if(u8TimeOut == 0U)
            {
                CanIf_bRxFlag =FALSE;
                CanIf_bTxFlag =FALSE;
                printf("M57TEST-SAFETY-CAN-0002 Test %s\n","Fail");
            }
            if ((CanIf_bTxFlag) && (u8TimeOut != 0U))
            {
                CanIf_bTxFlag =FALSE;
                #ifdef CAN_DEBUG
                printf("CAN 3 send frame CAN ID: %x \n",Can_PduInfo_8Bytes_CAN3.id);
                #endif
                printf("M57TEST-SAFETY-CAN-0002 Test %s\n","Success");

            }
            #if (CAN_MAINFUNCTION_MULTIPLE_READ  == STD_OFF)
            Can_MainFunction_Read(); // CAN4 poll read
            #else
            Can_MainFunction_Read_0();
            #endif
            if((CanIf_bRxFlag) && (u8TimeOut != 0U))
            {
                CanIf_bRxFlag =FALSE;
                #ifdef CAN_DEBUG
                printf("CAN4 receive CAN message ID: %x \n",my_test_CAN_data_info.ID);
                #endif
            }
        }

        u8TimeOut = 100U;
        /*CAN4 : CAN4 TX MB ID 0X140, RX LegacyFIFO filter ID 0X140 0X148~0X14E ,TX/RX poll mode*/
        if((Can_Write(CanHardwareObject_8, &Can_PduInfo_8Bytes_CAN4) == E_OK))
        {
            while((!CanIf_bTxFlag) && (u8TimeOut != 0U))
            {
                #if(CAN_MAINFUNCTION_MULTIPLE_WRITE  == STD_OFF)
                Can_MainFunction_Write(); // CAN 4 poll write
                #else
                Can_MainFunction_Write_0(); // CAN 4 poll write
                #endif
                Mcal_DelayUs(100U);
                u8TimeOut--;
            }
            if(u8TimeOut == 0U)
            {
                CanIf_bRxFlag =FALSE;
                CanIf_bTxFlag =FALSE;
                printf("M57TEST-SAFETY-CAN-0003 Test %s\n","Fail");
            }
            if ((CanIf_bTxFlag) && (u8TimeOut != 0U))
            {
                CanIf_bTxFlag =FALSE;
                #ifdef CAN_DEBUG
                printf("CAN 4 send frame CAN ID: %x \n",Can_PduInfo_8Bytes_CAN4.id);
                #endif
                printf("M57TEST-SAFETY-CAN-0003 Test %s\n","Success");
            }
        }
        /*CAN 4 -> CAN3 */
        u8TimeOut = 100U;
        Can_PduInfo_8Bytes_CAN4.id = 0x142;
        if((Can_Write(CanHardwareObject_8, &Can_PduInfo_8Bytes_CAN4) == E_OK))
        {
            while((!CanIf_bTxFlag) && (u8TimeOut != 0U))
            {
                #if (CAN_MAINFUNCTION_MULTIPLE_WRITE  == STD_OFF)
                Can_MainFunction_Write(); // CAN 4 poll write
                #else
                Can_MainFunction_Write_0(); // CAN 4 poll write
                #endif
                Mcal_DelayUs(100U);
                u8TimeOut--;
            }
            if(u8TimeOut == 0U)
            {
                CanIf_bRxFlag =FALSE;
                CanIf_bTxFlag =FALSE;
                printf("M57TEST-SAFETY-CAN-0004 Test %s\n","Fail");
            }
            if((CanIf_bTxFlag) && (u8TimeOut != 0U))
            {
                CanIf_bTxFlag =FALSE;
                #ifdef CAN_DEBUG
                printf("CAN 4 send frame CAN ID: %x \n",Can_PduInfo_8Bytes_CAN4.id);
                #endif
                printf("M57TEST-SAFETY-CAN-0004 Test %s\n","Success");

            }
            if((CanIf_bRxFlag) && (u8TimeOut != 0U))
            {
                CanIf_bRxFlag =FALSE;
                #ifdef CAN_DEBUG
                printf("CAN3 receive CAN message ID: %x \n",my_test_CAN_data_info.ID);
                #endif
            }
        }
        #endif

    #if (CAN_EVB_CAN5FD_TEST == STD_ON)
        uint16 count_CAN5 = 10U;
        /*CAN 5 FD MODE : TX MB interrupt，RX ENHANCE FIFO interrupt*/
        while (count_CAN5--)
        {
            u8TimeOut = 100U;
            if((Can_Write(CanHardwareObject_9, &Can_PduInfo_64Bytes_CAN5) == E_OK))
            {
                CanIf_bTxFlag = FALSE;
                CanIf_bRxFlag = FALSE;
                while((!CanIf_bTxFlag) && (u8TimeOut != 0U))
                {
                    // Can_MainFunction_Write();
                    Mcal_DelayUs(100U);
                    u8TimeOut--;
                }
                if(u8TimeOut == 0U)
                {
                    CanIf_bRxFlag =FALSE;
                    CanIf_bTxFlag =FALSE;
                    printf("M57TEST-SAFETY-CAN-0005 Test %s\n","Fail");
                }
                if((CanIf_bTxFlag) && (u8TimeOut != 0U))
                {
                    CanIf_bTxFlag =FALSE;
                    #ifdef CAN_DEBUG
                    printf("CAN 5 send frame CAN ID: %x \n",Can_PduInfo_64Bytes_CAN5.id);
                    #endif
                    printf("M57TEST-SAFETY-CAN-0005 Test %s\n","Success");
                }
                Mcal_DelayMs(1U);
                if((CanIf_bRxFlag) && (u8TimeOut != 0U))
                {
                    CanIf_bRxFlag =FALSE;
                    #ifdef CAN_DEBUG
                    printf("CAN5 receive CAN message ID: %x \n",my_test_CANFD_data_info.ID);
                    #endif
                    printf("M57TEST-SAFETY-CAN-0006 Test %s\n","Success");
                    /*CAN 5 RX ENHANCE FIFO MOde*/
                }
                Can_PduInfo_64Bytes_CAN5.id ++;
                Can_PduInfo_64Bytes_CAN5.id |= CANID_TYPE_FD_FRAME_MASK;
                if(Can_PduInfo_64Bytes_CAN5.id == ((uint32)0x51A | CANID_TYPE_FD_FRAME_MASK))
                {
                    Can_PduInfo_64Bytes_CAN5.id = ((uint32)0x510 | CANID_TYPE_FD_FRAME_MASK);
                }
            }
        }
    #endif
    /*
    CAN5: CANFD TX MB, CANFD RX Enhance fifo individual filter ID 0x522~0x528 TX/RX interupt mode
    CAN6: CANFD TX MB, CANFD RX Enhance fifo individual filter ID 0x620 0x610 TX/RX poll mode
    */

    #if (CAN5_CAN6_CANFD_LOOP_TEST == STD_ON)
        uint8 count_CAN5_CAN6_LOOP = 2U;
        /*CAN5 -> CAN6 : CAN5 TX MB ID 0X510, CAN6 ENHANCE FIFO ID filter 0x610 0x620  */
        while (count_CAN5_CAN6_LOOP--)
        {
            u8TimeOut = 100U;
            if((Can_Write(CanHardwareObject_9, &Can_PduInfo_64Bytes_CAN5) == E_OK))
            {
                CanIf_bTxFlag = FALSE;
                while((!CanIf_bTxFlag) && (u8TimeOut != 0U))
                {
                    Mcal_DelayUs(100U);
                    u8TimeOut--;
                }
                if(u8TimeOut == 0U)
                {
                    CanIf_bRxFlag =FALSE;
                    CanIf_bTxFlag =FALSE;
                    printf("M57TEST-SAFETY-CAN-0007 Test %s\n","Fail");
                }
                if((CanIf_bTxFlag) && (u8TimeOut != 0U))
                {
                    CanIf_bTxFlag =FALSE;
                    #ifdef CAN_DEBUG
                    printf("CAN 5 send frame CAN ID: %x \n",Can_PduInfo_64Bytes_CAN5.id);
                    #endif
                }
                Mcal_DelayUs(500U);
                /*CAN6 config CAN Enhance FIFO mode */
                Can_MainFunction_Read(); // CAN6 poll read
                if((CanIf_bRxFlag) && (u8TimeOut != 0U))
                {
                    CanIf_bRxFlag =FALSE;
                    #ifdef CAN_DEBUG
                    printf("CAN6 receive CAN message ID: %x \n",my_test_CANFD_data_info.ID);
                    #endif
                    printf("M57TEST-SAFETY-CAN-0007 Test %s\n","Success");
                    /*CAN 6 RX ENHANCE FIFO MOde*/
                }
                Can_PduInfo_64Bytes_CAN5.id = ((uint32)0x620 | CANID_TYPE_FD_FRAME_MASK);
            }
        }
    /*CAN6 -> CAN5 : CAN6 TX MB ID 0X610, CAN2 MB ID filter 0x522~0x528  */
        count_CAN5_CAN6_LOOP = 2U;
        while (count_CAN5_CAN6_LOOP--)
        {
            u8TimeOut = 100U;
            if((Can_Write(CanHardwareObject_6, &Can_PduInfo_64bytes_CAN6) == E_OK))
            {
                CanIf_bTxFlag = FALSE;
                while((!CanIf_bTxFlag) && (u8TimeOut != 0U))
                {
                    Can_MainFunction_Write(); // CAN6 poll write
                    Mcal_DelayUs(100U);
                    u8TimeOut--;
                }
                if(u8TimeOut == 0U)
                {
                    CanIf_bRxFlag =FALSE;
                    CanIf_bTxFlag =FALSE;
                    printf("M57TEST-SAFETY-CAN-0008 Test %s\n","Fail");
                }
                if((CanIf_bTxFlag) && (u8TimeOut != 0U))
                {
                    CanIf_bTxFlag =FALSE;
                    #ifdef CAN_DEBUG
                    printf("CAN 6 send frame CAN ID: %x \n",Can_PduInfo_64bytes_CAN6.id);
                    #endif
                }
                Mcal_DelayUs(500U);
                if((CanIf_bRxFlag) && (u8TimeOut != 0U))
                {
                    CanIf_bRxFlag =FALSE;
                    #ifdef CAN_DEBUG
                    printf("CAN5 receive CAN message ID: %x \n",my_test_CANFD_data_info.ID);
                    #endif
                    printf("M57TEST-SAFETY-CAN-0008 Test %s\n","Success");
                }
                Can_PduInfo_64bytes_CAN6.id = ((uint32)0x527 | CANID_TYPE_FD_FRAME_MASK);
            }
        }
    #endif

    #if (CAN2_CANFD_SPI_PHY_TEST == STD_ON)
    if(CAN_TRCV_TJA1145_Init_Sta == E_OK)
    {
        Can_SetControllerMode(CanConf_CanController_CanController_2, CAN_CS_STOPPED);
    }

    //TJA1145 SLEEP TEST
    #if (CANTRCV_TJA1145_PN_SUPPORT == STD_ON)
    if(CAN_TRCV_TJA1145_Init_Sta == E_OK)
    {
        Init_Ret = CanTrcv_Tja1145_Sleep();
        printf("CAN TRCV TJA145 Sleep Ret :%d\r\n",Init_Ret);
    }
    #endif
    #endif

    #ifdef CAN3_CAN4_CAN_LOOP_TEST
        #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
        Can_SetIcomConfiguration(CanConf_CanController_CanController_3,1);// CAN3 PN wake id 0x355
        (void)Can_Set_Enter_DozeMode(CanConf_CanController_CanController_3);
        Can_SetIcomConfiguration(CanConf_CanController_CanController_4,2);// CAN4 PN wake id 0x455
        (void)Can_Set_Enter_DozeMode(CanConf_CanController_CanController_4);
        #else
        Can_SetControllerMode(CanConf_CanController_CanController_3, CAN_CS_STOPPED);
        Can_SetControllerMode(CanConf_CanController_CanController_4, CAN_CS_STOPPED);
        #endif
    #endif

    #if ((CAN5_CAN6_CANFD_LOOP_TEST == STD_ON))
    Can_SetControllerMode(CanConf_CanController_CanController_5, CAN_CS_STOPPED);
    #endif

    #if (CAN5_CAN6_CANFD_LOOP_TEST == STD_ON)
    Can_SetControllerMode(CanConf_CanController_CanController_6, CAN_CS_STOPPED);
    #endif

    #if (CAN_EVB_CAN5FD_TEST == STD_OFF) && (CAN_PUBLIC_ICOM_SUPPORT == STD_OFF)
    Can_DeInit();
    #endif
}

#if (CAN_EVB_CAN5FD_TEST == STD_ON)
void CAN5_Demo_RX_MSG(void)
{
    if(CanIf_bRxFlag)
    {
        CanIf_bRxFlag =FALSE;
        printf("CAN 5 receive frame CAN ID: %x \r\n",my_test_CANFD_data_info.ID);
    }
}

void CAN5_RX_ERR_Get(uint8* pRx_Err_cnt)
{
    (void)Can_GetControllerRxErrorCounter(CanConf_CanController_CanController_5,pRx_Err_cnt);
}

void CAN5_TX_ERR_Get(uint8* pTx_Err_cnt)
{
    (void)Can_GetControllerTxErrorCounter(CanConf_CanController_CanController_5,pTx_Err_cnt);
}
#endif
