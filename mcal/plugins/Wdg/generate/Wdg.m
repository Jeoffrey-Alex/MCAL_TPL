[!NOCODE!][!//

[!// Constant that defines the maximum number of Wdg instances
[!VAR "WdgMaxNumberOfInstances"="num:i(count(ecu:list('Wdg.WdgInstance')))"!]

[!// MACRO for defining which instances will be used
[!MACRO "WdgInstanceMacro","SwtInstance"!]
[!NOCODE!]
[!VAR "MacWdgFoundInstance"="0"!]
[!LOOP "WdgSettingsConfig/*"!]
       [!IF "node:value(./WdgInstance) = $SwtInstance"!]
       [!VAR "MacWdgFoundInstance"="1"!]
    [!ENDIF!]
[!ENDLOOP!]
[!ENDNOCODE!]
/**
  * @brief  This constant specifies if the instance of the WDG is selected or not
  */
[!IF "$MacWdgFoundInstance = 1 "!][!/*
    */!]#define WDG_INSTANCE[!"num:i(substring-after($SwtInstance,'WWDT')-4)"!] (STD_ON)
[!ELSE!][!/*
    */!]#define WDG_INSTANCE[!"num:i(substring-after($SwtInstance,'WWDT')-4)"!] (STD_OFF)
[!ENDIF!]
[!ENDMACRO!]

[!// MACRO for checking that the Gpt callback has been set
[!MACRO "WdgCheckCbkNotification","SwtInstance"!]
[!NOCODE!]
[!LOOP "WdgSettingsConfig/*"!]
    [!IF "./WdgInstance = $SwtInstance"!]
        [!IF "node:exists(node:ref(./WdgExternalTriggerCounterRef)/GptNotification)"!]
            [!IF "node:ref(./WdgExternalTriggerCounterRef)/GptNotification != concat('Wdg_Cbk_GptNotification',num:i(substring-after($SwtInstance,'WWDT')-4))"!]
                [!ERROR!] The GptNotification handler for [!"$SwtInstance"!] must be Wdg_Cbk_GptNotification[!"num:i(substring-after($SwtInstance,'WWDT')-4)"!][!ENDERROR!]
            [!ENDIF!]
        [!ELSE!]
            [!ERROR!] The channel GptNotification for [!"$SwtInstance"!] must be set up and the notification handler must be Wdg_Cbk_GptNotification[!"num:i(substring-after($SwtInstance,'WWDT')-4)"!][!ENDERROR!]
        [!ENDIF!]
        [!IF "node:value(./WdgInterruptEnable)"!]
           [!IF "text:uniq(../*/WdgCallbackNotification,./WdgCallbackNotification)"!]
		   [!ELSE!]
               [!ERROR!] [!"$SwtInstance"!] WdgCallbackNotification must be unique"!][!ENDERROR!]
           [!ENDIF!]
        [!ENDIF!]
    [!ENDIF!]
[!ENDLOOP!]
[!ENDNOCODE!]

[!ENDMACRO!]

[!// MACRO for defining mode configuration
[!MACRO "WdgModeConfig","WdgMode"!]
    (uint32)(WDG_ENABLED_U32[!/* 
    */!][!IF "node:value(concat(concat('./',$WdgMode),'/WdgWindowMode'))"!]| WDG_TRIGGER_MODE_WINDOW_U32[!ENDIF!][!/*
    */!][!IF "node:value(./WdgInterruptEnable)"!]| WDG_INTERRUPT_ENABLE_U32[!ENDIF!][!/*
    */!] ), /* WDG Control and configuration */
    (uint32)[!"num:inttohex(num:i(node:value(concat(concat('./',$WdgMode),'/WdgTimeoutPeriod')) * node:value(concat(concat('./',$WdgMode),'/WdgClockValue')) * 1000),8)"!],  /* Time-out config */
    (uint32)[!IF "node:value(concat(concat('./',$WdgMode),'/WdgWindowMode'))"!][!/*
    */!][!"num:inttohex(num:i(node:value(concat(concat('./',$WdgMode),'/WdgWindowPeriod'))* node:value(concat(concat('./',$WdgMode),'/WdgClockValue')) * 1000),8)"!][!/*
    */!][!ELSE!][!"num:inttohex(num:i(node:value(concat(concat('./',$WdgMode),'/WdgTimeoutPeriod')) * node:value(concat(concat('./',$WdgMode),'/WdgClockValue')) * 1000),8)"!][!ENDIF!],  /* Window config */
    (uint32)[!"node:value(concat(concat('./',$WdgMode),'/WdgClockValue'))"!] /*WDT internal clock frequency in KHz*/
[!ENDMACRO!]

[!// MACRO for defining configuration sets
[!MACRO "WdgConfigSet","WdgSwtInstance", "WdgMisraRef", "WdgConfigType"!]
[!NOCODE!]
[!ENDNOCODE!]

/**
 * @violates @ref [!"$WdgMisraRef"!] MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 * functions at file scope shall have internal linkage unless external linkage is required.
 */
const Wdg_Wdt_ConfigType Wdg_Wdt_OffModeSettings_[!"num:i(substring-after($WdgSwtInstance,'WWDT')-4)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]=
{
    (uint32)0x00000000,  /* WDG Control and configuration */
    (uint32)0x0001ffff,  /*Timeout config*/
    (uint32)0x00000000,  /* Window config */
    (uint32)24000        /* Internal clock frequency in KHz*/
};

[!LOOP "WdgSettingsConfig/*"!][!//

[!IF "node:value(./WdgInstance) = $WdgSwtInstance"!][!//

 /** @violates @ref [!"$WdgMisraRef"!] MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
  *   functions at file scope shall have internal linkage unless external linkage is required.
  */
const Wdg_Wdt_ConfigType Wdg_Wdt_SlowModeSettings_[!"@index"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]=
{[!CALL "WdgModeConfig","WdgMode" = "'WdgSettingsSlow'"!]};


/** @violates @ref [!"$WdgMisraRef"!] MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required.
 */
const Wdg_Wdt_ConfigType Wdg_Wdt_FastModeSettings_[!"@index"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]=
{[!CALL "WdgModeConfig","WdgMode" = "'WdgSettingsFast'"!]};

[!VAR "MacWdgNotificationValue"="node:value(./WdgCallbackNotification)"!]
/**
* @brief  This constant contains the configuration set for the postbuild time
*/
/** @violates @ref [!"$WdgMisraRef"!] MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required. */

const Wdg_ConfigType [!"@name"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!] =
{
    [!"node:value(./WdgDefaultMode)"!],
    WDG_IPW_INSTANCE[!"num:i(substring-after($WdgSwtInstance,'WWDT')-4)"!],
    (Gpt_ChannelType)GptConf_GptChannelConfiguration_[!"text:split(./WdgExternalTriggerCounterRef ,'/')[5]"!],
    (uint32)[!"num:i(node:value(node:ref(./WdgExternalTriggerCounterRef)/GptChannelTickFrequency)div 1000)"!],
    { &Wdg_Wdt_OffModeSettings_[!"num:i(substring-after($WdgSwtInstance,'WWDT')-4)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!], &Wdg_Wdt_SlowModeSettings_[!"@index"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!], &Wdg_Wdt_FastModeSettings_[!"@index"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]},
    [!IF "normalize-space($MacWdgNotificationValue) = 'NULL' or normalize-space($MacWdgNotificationValue) = 'NULL_PTR' or ./WdgInterruptEnable = 'false'"!]NULL_PTR[!ELSE!]&[!"$MacWdgNotificationValue"!][!ENDIF!] /* WdgCallbackNotification */
};
[!ENDIF!]
[!ENDLOOP!]
[!ENDMACRO!]

[!// MACRO for defining wich isrs are used configuration
[!MACRO "WdgNotificationMacro","WdgSwtInstance"!]
[!LOOP "WdgSettingsConfig/*"!][!//
[!IF "node:value(./WdgInstance) = $WdgSwtInstance"!][!//
[!IF "node:value(./WdgInterruptEnable) = 'true'"!]
[!IF "(normalize-space(node:value(./WdgCallbackNotification)) !='NULL')"!]
/**
 *   @brief External Notifications for Wdg Interrupt
 */[!CR!]
extern void [!"node:value(./WdgCallbackNotification)"!](void);
[!ENDIF!]
[!ENDIF!]
[!ENDIF!]
[!ENDLOOP!]
[!ENDMACRO!]

[!// MACRO for defining wich isrs are used configuration
[!MACRO "WdgIsr"!]
[!LOOP "WdgSettingsConfig/*"!][!//
[!IF "node:value(./WdgInterruptEnable) = 'true'"!]

/**
* @brief  This variable will indicate if the [!"./WdgInstance"!] ISR is used
*/
#define  WDG_[!"./WdgInstance"!]_ISR_USED
[!ENDIF!][!ENDLOOP!][!//
[!ENDMACRO!]

[!MACRO "WdgExportDriverConfiguration"!]
[!NOCODE!][!//
[!CODE!][!//
/** 
 * @violates @ref Wdg_Cfg_h_REF_2 MISRA 2004 Required Rule 19.4 C macros shall only expand to...
 */
#define WDG_CONF_PB \
[!ENDCODE!][!//
[!VAR "num_confg" = "num:i(count(WdgSettingsConfig/*))"!][!//
[!VAR "num_confgIndex"="0"!][!//
[!LOOP "WdgSettingsConfig/*"!][!//
[!VAR "num_confgIndex" = "$num_confgIndex + 1"!][!//
[!VAR "configName" = "@name"!][!//
[!IF "var:defined('postBuildVariant')"!][!//
    [!VAR "variantIndex"="0"!][!//
    [!VAR "variantNumber"="variant:size()"!][!//
    [!LOOP "variant:all()"!][!VAR "variantIndex"="$variantIndex + 1"!][!//
    [!//
        [!CODE!][!WS4!]extern const Wdg_ConfigType [!"$configName"!]_[!"."!];[!IF "($variantIndex < $variantNumber) or ($num_confgIndex < $num_confg)"!]\[!ENDIF!][!CR!][!ENDCODE!]
    [!ENDLOOP!][!//
[!ELSE!][!//
    [!CODE!][!WS4!]extern const Wdg_ConfigType [!"$configName"!];[!IF "($num_confgIndex < $num_confg)"!]\[!ENDIF!][!CR!][!ENDCODE!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
[!ENDMACRO!]

[!ENDNOCODE!]
