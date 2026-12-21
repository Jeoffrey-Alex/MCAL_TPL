[!NOCODE!][!//
/**
  @file    Icu.m
  @version 1.0.0

  @brief   AUTOSAR Icu - plugin check.
  @details Version checks.

  Project AUTOSAR 4.4 MCAL
  Patform M57
  Peripheral Ecap ExtIrq WKPU
  Dependencies none

  ARVersion 4.4.0
  ARRevision ASR_REL_4_4_REV_0001
  ARConfVariant
  SWVersion 1.0.0
  BuildVersion M57_MCAL_1_0_0_RTM_ASR_REL_4_4_REV_0001_20240423

  (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
  All Rights Reserved.
*/
/*==================================================================================================
==================================================================================================*/
[!// MACRO for creating the mapping between hardware channels and logical channels
[!MACRO "ICU_VARIABLES"!][!//
[!NOCODE!][!//
    [!VAR "OutNumIcuChannels" = "num:i(count(IcuChannel/*))"!][!//
    [!VAR "OutNumIcuChannelsUsingEcap" = "0"!][!//
    [!VAR "OutNumIcuChannelsUsingExtIrq"  = "0"!][!//
    [!VAR "OutNumIcuChannelsUsingWkpu"  = "0"!][!//

    [!LOOP "IcuChannel/*"!][!//
        [!//Update variables storing number of Icu channels using either Ecap, ExtIrq or Wkpu
        [!IF "contains(IcuMeasurementMode,'ICU_MODE_ECAP')"!][!//
            [!VAR "OutNumIcuChannelsUsingEcap" = "$OutNumIcuChannelsUsingEcap + 1"!][!//
        [!ELSEIF "contains(IcuMeasurementMode,'ICU_MODE_EXTERNAL_IRQ')"!][!//
            [!VAR "OutNumIcuChannelsUsingExtIrq" = "$OutNumIcuChannelsUsingExtIrq + 1"!][!//
        [!ELSEIF "contains(IcuMeasurementMode,'ICU_MODE_WAKEUP')"!][!//
            [!VAR "OutNumIcuChannelsUsingWkpu" = "$OutNumIcuChannelsUsingWkpu + 1"!][!//
        [!ENDIF!][!//
    [!ENDLOOP!][!//
[!ENDNOCODE!][!//
[!ENDMACRO!][!//


[!MACRO "ICU_CHECK_CHANNEL_VALID"!]
[!NOCODE!]
[!VAR "ChannelCheck" = "'false'"!][!//
[!SELECT "IcuConfigSet"!][!//
[!LOOP "./IcuChannel/*"!][!//
    [!IF "contains(IcuMeasurementMode,'ICU_MODE_EXTERNAL_IRQ')"!][!//
        [!IF "node:exists(IcuExternalIrqDetection/IcuExternalIrqDetection_0)"!][!//
            [!VAR "ChannelCheck" = "'true'"!][!//
            [!VAR "IrqGpio" = "(node:value(IcuExternalIrqDetection/IcuExternalIrqDetection_0/ExtIrqGpioGroup) - 1) * 32 + node:value(IcuExternalIrqDetection/IcuExternalIrqDetection_0/ExtIrqGpioOffset)"!][!//
            [!SELECT "/AUTOSAR/TOP-LEVEL-PACKAGES/Port/ELEMENTS/Port/PortConfigSet"!][!//
            [!LOOP "PortContainer/*"!][!//
                [!SELECT "PortPin"!][!//
                [!LOOP "./*"!][!//
                    [!SELECT "node:current()"!] [!//
                    [!IF "num:i($IrqGpio) = num:i(PortPinId)"!]
                        [!IF "node:value(PortPinInterruptEnable)!='true'"!]
                            [!ERROR "IcuExternalIrqDetection gpio error: Please config irq-pin in PORT module"!]
                        [!ENDIF!][!//
                    [!ENDIF!][!//
                    [!ENDSELECT!][!//
                [!ENDLOOP!][!//
                [!ENDSELECT!][!//
            [!ENDLOOP!][!//
            [!ENDSELECT!][!//
        [!ENDIF!][!//
        [!IF "$ChannelCheck = 'false'"!][!//
            [!ERROR!] **** Error: There is at least 1 ExitIrq channel configured IcuExternalIrqDetection_0, when select ICU_MODE_EXTERNAL_IRQ mode. ****[!ENDERROR!][!//
        [!ENDIF!][!//
    [!ENDIF!][!//
    [!VAR "ChannelCheck" = "'false'"!][!//
    [!IF "contains(IcuMeasurementMode,'ICU_MODE_ECAP')"!][!//
        [!IF "(node:exists(IcuEcapMeasurement/IcuEcapMeasurement_0) and node:exists(//IcuEcapPhyCfg_0))"!][!//
            [!VAR "ChannelCheck" = "'true'"!][!//
        [!ENDIF!][!//
        [!IF "$ChannelCheck = 'false'"!][!//
            [!ERROR!] **** Error: There is at least 1 Ecap channel configured IcuEcapMeasurement_0 and IcuEcapPhyCfg_0, when select ICU_MODE_ECAP mode. ****[!ENDERROR!][!//
        [!ENDIF!][!//
    [!ENDIF!][!//
    [!VAR "ChannelCheck" = "'false'"!][!//
    [!IF "contains(IcuMeasurementMode,'ICU_MODE_WAKEUP')"!][!//
        [!IF "node:exists(IcuWakeup/IcuWakeup_0)"!][!//
            [!VAR "ChannelCheck" = "'true'"!][!//
        [!ENDIF!][!//
        [!IF "$ChannelCheck = 'false'"!][!//
            [!ERROR!] **** Error: There is at least 1 Wakeup channel configured IcuWakeup_0, when select ICU_MODE_WAKEUP mode. ****[!ENDERROR!][!//
        [!ENDIF!][!//
    [!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!ENDNOCODE!]
[!ENDMACRO!]


[!// MACRO for generating the notification function prototype
[!MACRO "ICU_GENERATE_NOTIFICATION_FUNCTIONS_PROTOTYPE", "MISRA_REF"="'Icu_PBCfg_c_5'"!]
[!NOCODE!]
[!CALL "ICU_CHECK_CHANNEL_VALID"!][!//
[!VAR "MacOuterLoopCounter" = "0"!][!//
[!SELECT "IcuConfigSet"!][!//
[!LOOP "./IcuChannel/*"!][!//
[!VAR "a" = "IcuMeasurementMode"!][!//
[!IF "(contains($a,'ICU_MODE_EXTERNAL_IRQ') and (IcuExternalIrqDetection/IcuExternalIrqDetection_0/IcuExternalIrqNotification != 'NULL_PTR') and (IcuExternalIrqDetection/IcuExternalIrqDetection_0/IcuExternalIrqNotification != 'NULL'))"!][!//
[!CODE!]
/**
 *   @brief External Notifications for ExtIrq Icu Channel[!"num:i($MacOuterLoopCounter)"!]
 *   @violates @ref [!"$MISRA_REF"!] violates Misra 8.8 Maybe used in multiple configuration variants
 */
extern void [!"IcuExternalIrqDetection/IcuExternalIrqDetection_0/IcuExternalIrqNotification"!](void);


[!ENDCODE!][!//
[!ENDIF!][!//
[!VAR "MacOuterLoopCounter" = "$MacOuterLoopCounter + 1"!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!VAR "MacOuterLoopCounter" = "0"!][!//
[!SELECT "IcuConfigSet"!][!//
[!LOOP "./IcuChannel/*"!][!//
[!VAR "a" = "IcuMeasurementMode"!][!//
[!IF "(contains($a,'ICU_MODE_ECAP') and (IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapEndNotification != 'NULL_PTR') and (IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapEndNotification != 'NULL'))"!][!//
[!CODE!][!//
/**
 *   @brief External Notifications for Ecap Icu Channel[!"num:i($MacOuterLoopCounter)"!]
 *   @violates @ref [!"$MISRA_REF"!] violates Misra 8.8 Maybe used in multiple configuration variants
 */
extern void [!"IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapEndNotification"!](void);


[!ENDCODE!][!//
[!ENDIF!][!//
[!IF "(contains($a,'ICU_MODE_ECAP') and node:exists(IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapOverflowNotification))"!][!//
[!IF "((IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapOverflowNotification != 'NULL_PTR') and (IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapOverflowNotification != 'NULL'))"!][!//
[!CODE!][!//
/**
 *   @brief External Overflow Notifications for Ecap Icu Channel[!"num:i($MacOuterLoopCounter)"!]
 *   @violates @ref [!"$MISRA_REF"!] violates Misra 8.8 Maybe used in multiple configuration variants
 */
extern void [!"IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapOverflowNotification"!](void);

[!ENDCODE!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "MacOuterLoopCounter" = "$MacOuterLoopCounter + 1"!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!ENDNOCODE!][!//
[!ENDMACRO!]


[!MACRO "ICU_GENERATE_ECAP_BUFFER"!][!//
[!NOCODE!][!//
[!VAR "EcapChannelIndex" = "0"!][!//
[!SELECT "IcuConfigSet"!][!//
[!LOOP "./IcuChannel/*"!][!//
[!IF "contains(IcuMeasurementMode,'ICU_MODE_ECAP')"!][!//
[!CODE!][!//
/** @brief AXERA-ECAP PWM Tx-Buf info Icu Chanle-[!"num:i($EcapChannelIndex)"!] */
struct Icu_AxeraEcap_PwmPtr Icu_Ecap_PwmPtr_Channel_[!"num:i($EcapChannelIndex)"!];

/** @brief AXERA-ECAP Capture Rx-Buf info Icu Chanle-[!"num:i($EcapChannelIndex)"!] */
uint32 Icu_Ecap_pRxbufPtr_Channel_[!"num:i($EcapChannelIndex)"!][1];

[!ENDCODE!][!//
[!ENDIF!][!//
[!VAR "EcapChannelIndex" = "$EcapChannelIndex + 1"!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!ENDNOCODE!][!//
[!ENDMACRO!][!//


[!MACRO "ICU_GENERATE_ECAP_CONFIGURATION"!][!//
[!NOCODE!][!//
[!SELECT "IcuConfigSet"!][!//
[!CALL "ICU_VARIABLES"!][!//
[!VAR "EcapChannelIndex" = "0"!][!//
[!VAR "EcapUssSendNodeSelEn" = "0"!][!//
[!VAR "EcapUssSendNodeSelCh" = "0"!][!//
[!IF "num:i($OutNumIcuChannelsUsingEcap) > 0"!][!//
[!CODE!][!//
/*
 *  @brief    ICU ECAP PWM Configuration Icu Chanle-[!"num:i($EcapChannelIndex)"!]
 */
struct Icu_AxeraEcap_PwmInfo Icu_AxeraEcap_PwmInfoCfg[[!"num:i($OutNumIcuChannelsUsingEcap)"!]] =
{
[!LOOP "./IcuChannel/*"!][!//
[!IF "contains(IcuMeasurementMode,'ICU_MODE_ECAP')"!][!//
[!VAR "EcapChannelIndex" = "$EcapChannelIndex + 1"!][!//
    {
        /** @brief AXERA-ECAP Which channel need pwm output */
[!WS "8"!][!//
[!SELECT "IcuEcapMeasurement/IcuEcapMeasurement_0"!][!//
[!LOOP "./IcuEcapChannelCfg/*"!][!//
[!IF "((IcuEcapChannelMode!='ICU_ECAP_FOR_CAPTURE'))"!][!//
BIT[!"num:i(IcuEcapChannelIndex)"!] | [!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!/*
        */!]0U,
        /** @brief AXERA-ECAP If mask tx IRQ */
[!IF "node:exists(IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapTxIrqMask)"!][!//
[!IF "IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapTxIrqMask='true'"!][!//
        1U,
[!ELSE!][!//
        0U,
[!ENDIF!][!//
[!ELSE!][!//
        0U,
[!ENDIF!][!//
        /** @brief AXERA-ECAP Parameters of pwm */
        &Icu_Ecap_PwmPtr_Channel_[!"num:i(IcuChannelId)"!]
    }[!IF "$EcapChannelIndex != $OutNumIcuChannelsUsingEcap"!],[!CR!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CR!][!//
};
[!ENDCODE!][!//


[!VAR "EcapChannelIndex" = "0"!][!//
[!CODE!][!//
/*
 *  @brief    ICU ECAP Capture Configuration Icu Chanle-[!"num:i($EcapChannelIndex)"!]
 */
struct Icu_AxeraEcap_RecvInfo Icu_AxeraEcap_RecvInfoCfg[[!"num:i($OutNumIcuChannelsUsingEcap)"!]] =
{
[!ENDCODE!][!//
[!LOOP "./IcuChannel/*"!][!//
[!IF "contains(IcuMeasurementMode,'ICU_MODE_ECAP')"!][!//
[!VAR "EcapChannelIndex" = "$EcapChannelIndex + 1"!][!//
[!CODE!][!//
    {
        /** @brief AXERA-ECAP capture mode */
[!IF "IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapCaptureMode='ICU_FALLING_EDGE'"!][!//
        E_ECAP_CAP_MODE_SIGNAL_FALLING,
[!ELSEIF "IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapCaptureMode='ICU_RISING_EDGE'"!][!//
        E_ECAP_CAP_MODE_SIGNAL_RISING,
[!ELSEIF "IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapCaptureMode='ICU_HIGH_LEVEL'"!][!//
        E_ECAP_CAP_MODE_PULSE_HIGH,
[!ELSEIF "IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapCaptureMode='ICU_LOW_LEVEL'"!][!//
        E_ECAP_CAP_MODE_PULSE_LOW,
[!ENDIF!][!//
        /** @brief AXERA-ECAP which channels used for capture */
[!WS "8"!][!//
[!SELECT "IcuEcapMeasurement/IcuEcapMeasurement_0"!][!//
[!LOOP "./IcuEcapChannelCfg/*"!][!//
[!IF "IcuEcapChannelMode!='ICU_ECAP_FOR_PWM'"!][!//
BIT[!"num:i(IcuEcapChannelIndex)"!] | [!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!/*
        */!]0U,
        /** @brief AXERA-ECAP Rx irq mask num */
[!IF "node:exists(IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapRxIrqMaskNum)"!][!//
        [!"num:i(IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapRxIrqMaskNum)"!]U,
[!ELSE!][!//
        3U,
[!ENDIF!][!//
        /** @brief AXERA-ECAP time0 used as main */
[!IF "IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapTimerSel='ICU_ECAP_TIMER0'"!][!//
        0U,
[!ELSE!][!//
        1U,
[!ENDIF!][!//
        /** @brief AXERA-ECAP data timeout time in us */
        [!"num:i(IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapTimeout0Us)"!]U,
        /** @brief AXERA-ECAP status timeout time in us */
        [!"num:i(IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapTimeout1Us)"!]U,
        /** @brief AXERA-ECAP size of Rxbuf[0][] */
        0U,
        /** @brief AXERA-ECAP Rxbuf pointer */
        Icu_Ecap_pRxbufPtr_Channel_[!"num:i(IcuChannelId)"!]
    }[!IF "$EcapChannelIndex != $OutNumIcuChannelsUsingEcap"!],[!ENDIF!]
[!ENDCODE!][!//
[!ENDIF!][!//ICU_MODE_ECAP
[!ENDLOOP!][!//
[!CODE!][!//
};
[!ENDCODE!][!//

[!CODE!][!//
/*
 *  @brief    ICU ECAP Common Configuration
 */
struct Icu_AxeraEcap_CommonInfo Icu_AxeraEcap_CommInfoCfg =
{
    /** @brief AXERA-ECAP Pad mode */
[!IF "IcuEcapPhyCfg/IcuEcapPhyCfg_0/IcuEcapPadMode='ICU_ECAP_PAD_DOUBLE'"!][!//
    E_ECAP_PAD_MODE_DOUBLE,
[!ELSE!][!//
    E_ECAP_PAD_MODE_SIGNAL,
[!ENDIF!][!//
    /** @brief AXERA-ECAP Pad polarity level */
[!IF "IcuEcapPhyCfg/IcuEcapPhyCfg_0/IcuEcapPadPolarity='ICU_ECAP_POLARITY_HIGH'"!][!//
    E_ECAP_PWM_POLARITY_HIGH,
[!ELSE!][!//
    E_ECAP_PWM_POLARITY_LOW,
[!ENDIF!][!//
    /** @brief AXERA-ECAP Capture switch mode */
[!IF "IcuEcapPhyCfg/IcuEcapPhyCfg_0/IcuEcapSwitchMode='ICU_ECAP_SWITCH_HW'"!][!//
    E_ECAP_CAP_SWITCH_MODE_HW
[!ELSE!][!//
    E_ECAP_CAP_SWITCH_MODE_SW
[!ENDIF!][!//
};
[!ENDCODE!][!//

[!ENDIF!][!//OutNumIcuChannelsUsingEcap>0
[!ENDSELECT!][!//
[!ENDNOCODE!][!//
[!ENDMACRO!][!//


[!// MACRO for creating the configuration pointer(s)
[!MACRO "ICU_GENERATE_CONFIGURATION","VARIANT"="'PB'", "MISRA_REF"="'Icu_PBCfg_c_3'"!][!//
[!SELECT "IcuConfigSet"!][!//
[!VAR "count" = "count(IcuChannel/*)"!][!//
[!VAR "Idx" = "1"!][!//
[!VAR "MacLoopVar"="0"!][!//
/*
 *  @brief    [!"$VARIANT"!] Default Configuration
 *  @violates @ref [!"$MISRA_REF"!] violates Misra 8.10 external ... could be made static
 */
Icu_ChannelConfigType Icu_InitChannel_[!"$VARIANT"!][[!"num:i(count(IcuChannel/*))"!]]=
{
[!FOR "x" = "0" TO "num:i(count(IcuChannel/*))"!][!//
[!LOOP "IcuChannel/*"!][!//
[!VAR "Loop"="num:i($MacLoopVar)"!][!//
[!IF "IcuChannelId = $Loop"!][!//
    /* [!"node:name(.)"!] */
    {
[!IF "IcuWakeupCapability"!][!//
        (((Icu_ParamType)ICU_WAKEUP_CAPABLE << ICU_WAKEUP_SHIFT) | ((Icu_ParamType)[!"IcuDefaultStartEdge"!] << ICU_EDGE_PARAM_SHIFT)),
[!ELSE!][!//
        ((Icu_ParamType)[!"IcuDefaultStartEdge"!] << ICU_EDGE_PARAM_SHIFT),
[!ENDIF!][!//
        /** @brief ICU channel MeasurementModeType */
[!IF "IcuMeasurementMode='ICU_MODE_ECAP'"!][!//
        (Icu_MeasurementModeType)ICU_MODE_TIMESTAMP,
[!ELSE!][!//
        (Icu_MeasurementModeType)ICU_MODE_SIGNAL_EDGE_DETECT,
[!ENDIF!][!//
        /** @brief ICU channel MeasurementSubModeType */
[!WS "8"!][!//
[!IF "IcuMeasurementMode='ICU_MODE_EXTERNAL_IRQ'"!](Icu_MeasurementSubModeType)0U[!ENDIF!][!//
[!IF "IcuMeasurementMode='ICU_MODE_ECAP'"!](Icu_MeasurementSubModeType)0U[!ENDIF!][!//
[!IF "IcuMeasurementMode='ICU_MODE_WAKEUP'"!](Icu_MeasurementSubModeType)0U[!ENDIF!][!//
[!IF "IcuMeasurementMode='ICU_MODE_TIMESTAMP'"!](Icu_MeasurementSubModeType)[!"IcuTimestampMeasurement/IcuTimestampMeasurementProperty"!][!ENDIF!][!//
[!IF "IcuMeasurementMode='ICU_MODE_SIGNAL_MEASUREMENT'"!](Icu_MeasurementSubModeType)[!"IcuSignalMeasurement/IcuSignalMeasurementProperty"!][!ENDIF!][!//
[!IF "IcuMeasurementMode='ICU_MODE_EDGE_COUNTER'"!](Icu_MeasurementSubModeType)[!"IcuDefaultStartEdge"!][!ENDIF!][!/*
        */!],
        /** @brief ICU channel notification */
[!WS "8"!][!//
[!IF "IcuMeasurementMode='ICU_MODE_WAKEUP'"!]NULL_PTR[!ENDIF!][!//
[!IF "IcuMeasurementMode='ICU_MODE_EXTERNAL_IRQ'"!][!//
[!IF "((IcuExternalIrqDetection/IcuExternalIrqDetection_0/IcuExternalIrqNotification != 'NULL_PTR') and (IcuExternalIrqDetection/IcuExternalIrqDetection_0/IcuExternalIrqNotification != 'NULL'))"!][!//
&[!"IcuExternalIrqDetection/IcuExternalIrqDetection_0/IcuExternalIrqNotification"!][!//
[!ELSE!][!//
NULL_PTR[!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "IcuMeasurementMode='ICU_MODE_ECAP'"!][!//
[!IF "((IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapEndNotification != 'NULL_PTR') and (IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapEndNotification != 'NULL'))"!][!//
&[!"IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapEndNotification"!][!//
[!ELSE!][!//
NULL_PTR[!//
[!ENDIF!][!//
[!ENDIF!][!/*
        */!],
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_ON)
        /** @brief ICU channel overflow notification */
[!IF "node:exists(IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapOverflowNotification)"!][!//
[!IF "IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapOverflowNotification!= 'NULL_PTR'"!][!//
        &[!"IcuEcapMeasurement/IcuEcapMeasurement_0/IcuEcapOverflowNotification"!],
[!ELSE!][!//
        NULL_PTR,
[!ENDIF!][!//
[!ELSE!][!//
        NULL_PTR,
[!ENDIF!][!//
#endif  /* ICU_OVERFLOW_NOTIFICATION_API */
#if (ICU_REPORT_WAKEUP_SOURCE == STD_ON)
[!IF "IcuWakeupCapability"!][!//
        (Icu_WakeupValueType)((uint32)((uint32)1U<<[!"as:ref(IcuWakeup/IcuChannelWakeupInfo)/EcuMWakeupSourceId"!]))
[!ELSE!][!//
        (Icu_WakeupValueType)0U
[!ENDIF!][!//
#endif /* ICU_REPORT_WAKEUP_SOURCE */
    }[!IF "$Idx!=$count"!],[!CR!][!ENDIF!][!//
[!VAR "Idx" = "$Idx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "MacLoopVar"="$MacLoopVar + 1"!][!//
[!ENDFOR!][!//
[!CR!][!//
};
[!ENDSELECT!][!//
[!ENDMACRO!][!//


[!// MACRO for creating the Ecap configuration pointer(s)
[!MACRO "ICU_GENERATE_IP_CONFIGURATION","VARIANT"="'PB'", "MISRA_REF"="'Icu_PBCfg_c_3'", "MISRA_REF_1"="'Icu_PBCfg_c_4'", "MISRA_REF_2"="'Icu_PBCfg_c_6'"!][!//
[!SELECT "IcuConfigSet"!][!//
[!CALL "ICU_VARIABLES"!][!//
[!IF "num:i($OutNumIcuChannelsUsingEcap)>0"!][!//
/*
 *  @brief    [!"$VARIANT"!] Default Ecap Configuration
 *  @violates @ref [!"$MISRA_REF"!] violates Misra 8.10 external ... could be made static
 *  @violates @ref [!"$MISRA_REF_1"!] violates Misra 1.4 Identifier clash
 */
Icu_Ecap_ChannelConfigType Icu_Ecap_ChannelConfig_[!"$VARIANT"!][[!"num:i($OutNumIcuChannelsUsingEcap)"!]] =
{
[!VAR "CurChannelId" = "0"!][!//
[!FOR "varCounter" = "0" TO "$OutNumIcuChannels"!][!//
[!LOOP "IcuChannel/*"!][!//
[!IF "IcuChannelId = $varCounter"!][!//
[!IF "contains(IcuMeasurementMode,'ICU_MODE_ECAP')"!][!//
    /** @brief [!"node:name(.)"!] */
    {
        /** @brief Ecap Channel used by the Icu channel */
        [!"num:i($CurChannelId)"!]U,
        /** @brief Ecap channel without interrupt */
        (boolean)FALSE,
        /** @brief PWM info used for output */
        &Icu_AxeraEcap_PwmInfoCfg[[!"num:i($CurChannelId)"!]],
        /** @brief Recv info used for input */
        &Icu_AxeraEcap_RecvInfoCfg[[!"num:i($CurChannelId)"!]],
        /** @brief bind Icu channel index */
        [!"num:i(IcuChannelId)"!]U
[!VAR "CurChannelId" = "$CurChannelId + 1"!][!//
    }[!IF "(num:i($CurChannelId))<(num:i($OutNumIcuChannelsUsingEcap))"!],[!ENDIF!]
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
};

/*
 *  @violates @ref [!"$MISRA_REF"!] violates Misra 8.10 external ... could be made static
 */
Icu_Ecap_IpConfigType Icu_EcapIcu_IpConfig_[!"$VARIANT"!] =
 {
    /** @brief Number of Ecap channels in the Icu configuration */
    (uint8)[!"num:i($OutNumIcuChannelsUsingEcap)"!],
    /** @brief Ecap common configuration */
    &Icu_AxeraEcap_CommInfoCfg,
    /** @brief Pointer to the array of Ecap channel configurations */
    &Icu_Ecap_ChannelConfig_[!"$VARIANT"!]
 };
[!ENDIF!][!//

[!IF "num:i($OutNumIcuChannelsUsingExtIrq)>0"!][!//
/*
 *  @brief    [!"$VARIANT"!] Default EXTIRQ Configuration
 *  @violates @ref [!"$MISRA_REF"!] violates Misra 8.10 external ... could be made static
 */
Icu_ExtIrq_ChannelConfigType Icu_ExtIrq_ChannelConfig_[!"$VARIANT"!][[!"num:i($OutNumIcuChannelsUsingExtIrq)"!]] =
{
[!VAR "CurChannelId" = "0"!][!//
[!FOR "varCounter" = "0" TO "$OutNumIcuChannels"!][!//
[!LOOP "IcuChannel/*"!][!//
[!IF "IcuChannelId = $varCounter"!][!//
[!IF "contains(IcuMeasurementMode,'ICU_MODE_EXTERNAL_IRQ')"!][!//
    /** @brief [!"node:name(.)"!] */
    {
        /** @brief ExtIrq HW Module and Channel used by the Icu channel */
        [!"num:i($CurChannelId)"!]U,
        /** @brief If used for wakeup */
[!IF "IcuWakeupCapability='true'"!][!//
        (boolean)TRUE,
[!ELSE!][!//
        (boolean)FALSE,
[!ENDIF!][!//
        /** @brief Port gpio index: (group -  1) * 32 + offset */
[!VAR "GpioGroup" = "IcuExternalIrqDetection/IcuExternalIrqDetection_0/ExtIrqGpioGroup"!][!//
[!VAR "GpioOffset" = "IcuExternalIrqDetection/IcuExternalIrqDetection_0/ExtIrqGpioOffset"!][!//
        [!"num:i(($GpioGroup - 1) * 32 + $GpioOffset)"!]U,
        /** @brief used by which ICU Channel */
        [!"num:i(IcuChannelId)"!]U
[!VAR "CurChannelId" = "$CurChannelId + 1"!][!//
    }[!IF "(num:i($CurChannelId))<(num:i($OutNumIcuChannelsUsingExtIrq))"!],[!ENDIF!]
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
};
/*
 *  @brief    [!"$VARIANT"!] Default EXTIRQ Configuration
 *  @violates @ref [!"$MISRA_REF"!] violates Misra 8.10 external ... could be made static
 */
Icu_ExtIrq_IpConfigType Icu_ExtIrqIcu_IpConfig_[!"$VARIANT"!] =
{
    /** @brief Number of ExtIrq channels in the Icu configuration */
    (uint8)[!"num:i($OutNumIcuChannelsUsingExtIrq)"!],
    /** @brief Pointer to the array of ExtIrq enabled Icu channel configurations */
    &Icu_ExtIrq_ChannelConfig_[!"$VARIANT"!]
};
[!ENDIF!][!//

[!IF "num:i($OutNumIcuChannelsUsingWkpu)>0"!][!//
/*
 *  @brief    [!"$VARIANT"!] Default WKPU Configuration
 *  @violates @ref [!"$MISRA_REF"!] violates Misra 8.10 external ... could be made static
 */
Icu_Wkpu_ChannelConfigType Icu_Wkpu_ChannelConfig_[!"$VARIANT"!][[!"num:i($OutNumIcuChannelsUsingWkpu)"!]] =
{
[!VAR "comma" = "1"!][!//
[!FOR "varCounter" = "0" TO "$OutNumIcuChannels"!][!//
[!LOOP "IcuChannel/*"!][!//
[!IF "IcuChannelId = $varCounter"!][!//
[!IF "contains(IcuMeasurementMode,'WKPU')"!][!//
    /** @brief [!"node:name(.)"!] */
    {
        /** @brief Wkpu HW Module and Channel used by the Icu channel */
        ICU_[!"node:value(node:ref(IcuWkpuChannelRef)/IcuWkpuChannel)"!],
        /** @brief Wkpu Default Start Edge */
        (uint8)[!"IcuDefaultStartEdge"!],
        /** @brief ExtIrq channel configuration parameters */
        (Icu_Wkpu_ControlType)0U
[!IF "node:ref(IcuWkpuChannelRef)/IcuWKPU_ISR_WIPUER"!][!//
        | (Icu_Wkpu_ControlType)((Icu_Wkpu_ControlType)ICU_WKPU_PULLUP_ENABLE << ICU_WKPU_PULLUP_ENABLE_PARAM_SHIFT)
[!ENDIF!][!//
[!IF "node:ref(IcuWkpuChannelRef)/Icu_EXT_ISR_WIFERDigitalFilter"!][!//
        | (Icu_Wkpu_ControlType)((Icu_Wkpu_ControlType)ICU_WKPU_INT_FILTER_ENABLE << ICU_WKPU_INT_FILTER_ENABLE_PARAM_SHIFT)
[!ENDIF!][!//
    }[!IF "(num:i($comma))<(num:i($OutNumIcuChannelsUsingWkpu))"!],[!ENDIF!]
[!VAR "comma"="$comma + 1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
};
 
/*
 *  @violates @ref [!"$MISRA_REF"!] violates Misra 8.10 external ... could be made static
 */
Icu_Wkpu_IpConfigType Icu_WkpuIcu_IpConfig_[!"$VARIANT"!] =
{
    /** @brief Number of Wkpu channels in the Icu configuration */
    (uint8)[!"num:i($OutNumIcuChannelsUsingWkpu)"!],
    /** @brief Pointer to the array of Wkpu enabled Icu channel configurations */
    &Icu_Wkpu_ChannelConfig_[!"$VARIANT"!]
 ;
[!ENDIF!][!//

/*
 * @brief   Icu channels IP related configuration array
 * @violates @ref [!"$MISRA_REF"!] violates Misra 8.10 external ... could be made static
 */
Icu_IpChannelConfigType Icu_IpChannelConfig_[!"$VARIANT"!][[!"num:i(count(IcuChannel/*))"!]] =
{
[!VAR "CurIcuChannelUsingEcap" = "0"!][!//
[!VAR "CurIcuChannelUsingExtIrq"  = "0"!][!//
[!VAR "CurIcuChannelUsingWkpu"  = "0"!][!//
[!VAR "comma" = "1"!][!//
[!FOR "varCounter" = "0" TO "$OutNumIcuChannels"!][!//
[!LOOP "IcuChannel/*"!][!//
[!IF "IcuChannelId = $varCounter"!][!//
    /** @brief [!"@name"!] */
    {
[!IF "contains(IcuMeasurementMode,'ICU_MODE_ECAP')"!][!//
        /** @brief IP type of this channel */
        ICU_ECAP_CHANNEL,
        /** @brief Index in the configuration table of the Ecap channels */
        (uint8)[!"num:i($CurIcuChannelUsingEcap)"!],
[!VAR "CurIcuChannelUsingEcap" = "$CurIcuChannelUsingEcap + 1"!][!//
[!ELSEIF "contains(IcuMeasurementMode,'ICU_MODE_EXTERNAL_IRQ')"!][!//
        /** @brief IP type of this channel */
        ICU_EXTIRQ_CHANNEL,
        /** @brief Index in the configuration table of the ExtIrq channels */
        (uint8)[!"num:i($CurIcuChannelUsingExtIrq)"!],
[!VAR "CurIcuChannelUsingExtIrq" = "$CurIcuChannelUsingExtIrq + 1"!][!//
[!ELSEIF "contains(IcuMeasurementMode,'ICU_MODE_WAKEUP')"!][!//
        /** @brief IP type of this channel */
        ICU_WKPU_CHANNEL,
        /** @brief Index in the configuration table of the Wkpu channels */
        (uint8)[!"num:i($CurIcuChannelUsingWkpu)"!],
[!VAR "CurIcuChannelUsingWkpu" = "$CurIcuChannelUsingWkpu + 1"!][!//
[!ENDIF!][!//
    }[!IF "(num:i($comma))<(num:i($OutNumIcuChannels))"!],[!ENDIF!]
[!VAR "comma"="$comma + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
};
[!ENDSELECT!][!//
[!ENDMACRO!][!//

[!ENDNOCODE!][!//