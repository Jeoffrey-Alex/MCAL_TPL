[!AUTOSPACING!]
[!NOCODE!]

/**
*   @file    Gpt.m
*   @version 1.0.0
*
*   @brief   AUTOSAR Gpt - Macros used to generate code template for GPT driver.
*   @details Macros used to generate code template for GPT driver.
*
*   @addtogroup GPT_MODULE
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : tmr32
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/


[!/* Avoid multiple inclusion */!]
[!IF "not(var:defined('GPT_BUILD_CHANNEL_MAP_M'))"!]
[!VAR "GPT_BUILD_CHANNEL_MAP_M"="'true'"!]




[!//This macros is used to build the hardware to logic map table
[!MACRO "BuildChannelMap"!]
    [!VAR "MacMaxModules"="num:i(ecu:list('Gpt.Num_Tmr32_Hw_Modules'))"!]
    [!VAR "MacMaxChannelId"="num:i(1)"!][!//number of channels included into a module


    [!//Hardware to logic channel mapping
    [!FOR "MacModuleId" = "4" TO "num:i($MacMaxModules) + 4 - 1"!][!//
        [!FOR "MacChannelId" = "0" TO "num:i($MacMaxChannelId)-1"!][!//
            [!VAR "MacChannelUsed"="0"!][!//
            [!FOR "MacLogicChannel" = "0" TO "num:i(count(GptChannelConfigSet/GptChannelConfiguration/*))"!][!//
                [!SELECT "GptChannelConfigSet/GptChannelConfiguration/*/GptChannelId[.=$MacLogicChannel]/.."!][!//
                    [!IF "GptHwChannel = concat('TMR32','_',num:i($MacModuleId),'_CH_0')"!]
                        [!CODE!]
        GptConf_GptChannelConfiguration_[!"node:name(.)"!][!ENDCODE!][!//
                        [!VAR "MacChannelUsed"="1"!][!//
                    [!ENDIF!][!//
                [!ENDSELECT!][!//
            [!ENDFOR!][!//

            [!IF "$MacChannelUsed=0"!][!//
                [!CODE!]
        GPT_CHN_NOT_USED[!ENDCODE!][!//
            [!ENDIF!][!//

        [!CODE!],[!ENDCODE!][!//

                [!CODE!] /*mapping of [!"concat('TMR32','_',num:i($MacModuleId),'_CH_',num:i($MacChannelId))"!]*/[!ENDCODE!][!//


        [!ENDFOR!][!//
    [!ENDFOR!][!//
[!ENDMACRO!]


[!//This macros is used to build the configuration structure for a config set.
[!MACRO "BuildConfigSet"!]

    [!FOR "x" = "0" TO "num:i(count(GptChannelConfigSet/GptChannelConfiguration/*))"!][!//
    [!SELECT "GptChannelConfigSet/GptChannelConfiguration/*/GptChannelId[.=$x]/.."!][!//

[!CODE!][!//
    {   /*[!"node:name(.)"!] configuration data*/
        [!IF "GptEnableWakeup"!](boolean)TRUE[!ELSE!](boolean)FALSE[!ENDIF!], /* Wakeup capability */
        [!IF "node:exists(GptNotification)"!][!IF "(GptNotification != '') and (GptNotification != 'NULL_PTR') and (GptNotification != 'NULL')"!]&[!"GptNotification"!][!ELSE!]NULL_PTR[!ENDIF!][!ELSE!]NULL_PTR[!ENDIF!], /* Channel notification */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
        (EcuM_WakeupSourceType)[!IF "node:exists(GptWakeupConfiguration)"!]((uint32)((uint32)1<<[!"as:ref(GptWakeupConfiguration/GptWakeupSourceRef)/EcuMWakeupSourceId"!]))[!ELSE!]0U[!ENDIF!], /* Wakeup information */
#endif
        (Gpt_ValueType)([!"num:i(GptChannelTickValueMax)"!]U), /* Maximum ticks value*/
        (Gpt_ChannelModeType)([!"GptChannelMode"!]), /* Timer mode:continous/one-shot */
        {
            (uint8)([!"GptHwChannel"!]), /* GPT physical channel no. */
            (uint8)(GPT_[!"substring-before(GptHwChannel, '_')"!]_MODULE), /* hardware module ID */
            [!IF "GptFreezeEnable"!](boolean)TRUE[!ELSE!](boolean)(FALSE)[!ENDIF!], /* Freeze Enable */
[!ENDCODE!]
[!CODE!][!//
        }
    }[!ENDCODE!][!//
[!ENDSELECT!][!//
[!CODE!][!//
[!IF "$x < num:i(count(GptChannelConfigSet/GptChannelConfiguration/*)) - 1"!],[!CR!][!ENDIF!]
[!ENDCODE!]
[!ENDFOR!][!//
[!ENDMACRO!]
[!ENDIF!] /* Avoid multiple inclusion ENDIF */
[!ENDNOCODE!]