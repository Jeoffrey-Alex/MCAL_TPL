[!NOCODE!]
[!MACRO "CheckDuplicates"!][!NOCODE!]
        [!VAR "ConfigIndexA" = "@name"!]
        [!LOOP "McuModuleConfiguration/McuClockSettingConfig/*"!]
            [!VAR "clockSettingMain" = "@name"!]
                [!VAR "ConfigIndexB" = "@name"!]
                [!IF "$ConfigIndexA!=$ConfigIndexB"!]
                    [!LOOP "McuModuleConfiguration/McuClockSettingConfig/*"!]
                        [!VAR "clockSettingSlave" = "@name"!]
                        [!IF "$clockSettingMain=$clockSettingSlave"!]
                            [!ERROR!]
    [!"$ConfigIndexA"!] contains McuClockSettingConfig [!"$clockSettingMain"!] which is duplicated in [!"$ConfigIndexB"!]
                            [!ENDERROR!]
                        [!ENDIF!]
                    [!ENDLOOP!]
                [!ENDIF!]
        [!ENDLOOP!]

        [!VAR "ConfigIndexA" = "@name"!]
        [!LOOP "McuModuleConfiguration/McuModeSettingConf/*"!]
            [!VAR "modeSettingMain" = "@name"!]
                [!VAR "ConfigIndexB" = "@name"!]
                [!IF "$ConfigIndexA!=$ConfigIndexB"!]
                    [!LOOP "McuModuleConfiguration/McuModeSettingConf/*"!]
                        [!VAR "modeSettingSlave" = "@name"!]
                        [!IF "$modeSettingMain=$modeSettingSlave"!]
                            [!ERROR!]
    [!"$ConfigIndexA"!] contains McuModeSettingConf [!"$modeSettingMain"!] which is duplicated in [!"$ConfigIndexB"!]
                            [!ENDERROR!]
                        [!ENDIF!]
                    [!ENDLOOP!]
                [!ENDIF!]
        [!ENDLOOP!]

        [!VAR "ConfigIndexA" = "@name"!]
        [!LOOP "McuModuleConfiguration/McuRamSectorSettingConf/*"!]
            [!VAR "ramSettingMain" = "@name"!]
                [!VAR "ConfigIndexB" = "@name"!]
                [!IF "$ConfigIndexA!=$ConfigIndexB"!]
                    [!LOOP "McuModuleConfiguration/McuRamSectorSettingConf/*"!]
                        [!VAR "ramSettingSlave" = "@name"!]
                        [!IF "$ramSettingMain=$ramSettingSlave"!]
                            [!ERROR!]
    [!"$ConfigIndexA"!] contains McuRamSectorSettingConf [!"$ramSettingMain"!] which is duplicated in [!"$ConfigIndexB"!]
                            [!ENDERROR!]
                        [!ENDIF!]
                    [!ENDLOOP!]
                [!ENDIF!]
        [!ENDLOOP!]
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "Mcu_Dem_Config"!][!// 
[!NOCODE!]
    [!VAR "McuDemEventParameter"!]MCU_E_TIMEOUT_FAILURE,MCU_E_INVALIDMODE_CONFIG,MCU_E_SSCM_CER_FAILURE[!ENDVAR!]
    [!VAR "DemErrorCount" = "num:i(count(text:split($McuDemEventParameter, ',')))"!]
    [!VAR "ConfigIndex" = "0"!]
[!CODE!]
#if (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
/**
* @brief        DEM error reporting configuration
* @details      Set the state and id for Mcal_DemErrorType.
*/
/** @violates @ref Mcu_Cfg_c_REF_7 MISRA 2004 Required Rule 8.10, external linkage ... */
CONST( Mcu_DemConfigType, MCU_CONST) Mcu_Dem_Config = 
{
[!ENDCODE!]
    [!FOR "Index" = "1" TO "num:i($DemErrorCount)"!]
        [!VAR "ErrorName" = "normalize-space(text:split($McuDemEventParameter, ',')[num:i($Index)])"!]
        [!IF "node:exists(McuModuleConfiguration/McuDemEventParameterRefs)"!]
            [!VAR "DemRefNode" = "concat('McuModuleConfiguration/McuDemEventParameterRefs/',$ErrorName)"!]
            [!IF "node:exists($DemRefNode)"!]
                [!IF "node:refvalid($DemRefNode)"!]
[!CODE!]
    /* DEM error reporting [!"$ErrorName"!] */
    {(uint32)STD_ON, DemConf_DemEventParameter_[!"node:ref(node:value($DemRefNode))/@name"!]}[!IF "$Index < $DemErrorCount"!],[!ENDIF!]
[!ENDCODE!]
                [!ELSE!]
                     [!ERROR "Invalid reference for $ErrorName"!]
                [!ENDIF!]
            [!ELSE!]
[!CODE!]
    /* DEM error reporting [!"$ErrorName"!] */
    {(uint32)STD_OFF, 0U}[!IF "$Index < $DemErrorCount"!],[!ENDIF!]
[!ENDCODE!]
            [!ENDIF!]
        [!ELSE!]
[!CODE!]
    /* DEM error reporting [!"$ErrorName"!] */
    {(uint32)STD_OFF, 0U}[!IF "$Index < $DemErrorCount"!],[!ENDIF!]
[!ENDCODE!]
        [!ENDIF!]
    [!ENDFOR!]
[!CODE!]
};
#endif /* (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF) */
[!ENDCODE!]
[!ENDNOCODE!]
[!ENDMACRO!]


[!MACRO "MCheckRamSection"!]
[!NOCODE!]
    [!VAR "tmp_m"="0"!]

    [!// stop generation if ram section base address is not aligned to 4 bytes
    [!VAR "tmp_m"="McuRamSectionBaseAddress"!]
    [!IF "$tmp_m mod 4 != 0"!]
        [!INFO!]
*****************
Error: Ram Section Base Address in [!"text:replace(node:path(.),'\/.+\/McuGeneralConfiguration','')"!] is not aligned to 4 bytes (current value: [!"$tmp_m"!])!
*****************
        [!ENDINFO!]
        [!//[!VAR "error"="$error+1"!]
    [!ENDIF!]

    [!// stop generation if ram section size is not multiple of 4
    [!VAR "tmp_m"="McuRamSectionSize"!]
    [!IF "$tmp_m mod 4 != 0"!]
        [!INFO!]
*****************
Error: Ram Section Size in [!"text:replace(node:path(.),'\/.+\/McuGeneralConfiguration','')"!] is not multiple of 4 (current value: [!"$tmp_m"!])!
*****************
        [!ENDINFO!]
        [!//[!VAR "error"="$error+1"!]
    [!ENDIF!]
[!ENDNOCODE!]	
[!ENDMACRO!]

[!MACRO "Mcu_Ram_Config","Type"!][!//
[!NOCODE!]

[!IF "num:i(count(McuModuleConfiguration/McuRamSectorSettingConf/*))>0"!]
    [!VAR "var"= "1"!]
    [!VAR "RamSector"= "num:i(count(McuModuleConfiguration/McuRamSectorSettingConf/*))-1"!]
[!CODE!]
/**
* @brief        Definition of RAM sections within the configuration structure.
* @details      Blocks of memory are initialized with a default data.
*               Configuration set by calling Mcu_InitClock() API.
*
*/
static const Mcu_RamConfigType Mcu_aRamConfig[!"$Type"!][!"num:i(@index)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][[!"num:i(count(McuModuleConfiguration/McuRamSectorSettingConf/*))"!]] =
{
[!ENDCODE!]
        [!LOOP "McuModuleConfiguration/McuRamSectorSettingConf/*"!]
            [!VAR "PCindex" = "@index"!]
            [!CALL "MCheckRamSection"!]
[!CODE!]
    {
        /* The ID for Ram Sector configuration. */
        (Mcu_RamSectionType)[!"num:i(McuRamSectorId)"!]U,

        /* RAM section base address: Start of Mcu_RamConfig[[!"@index"!]]. */
        /** @violates @ref Mcu[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!IF "$Type = '_PC'"!]Cfg[!ELSE!]_PBcfg[!ENDIF!]_c_REF_4 MISRA 2004 Required Rule 11.1, conversion from pointer to integer */
        /** @violates @ref Mcu[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!IF "$Type = '_PC'"!]Cfg[!ELSE!]_PBcfg[!ENDIF!]_c_REF_5 MISRA 2004 Advisory Rule 11.4, cast between pointer and object */
        /** @violates @ref Mcu[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!IF "$Type = '_PC'"!]Cfg[!ELSE!]_PBcfg[!ENDIF!]_c_REF_10 MISRA 2004 Required Rule 11.3, the cast is used to access a linker symbol */
        (uint8*)[!"num:inttohex(McuRamSectionBaseAddress,8)"!]U,

        /* RAM section size (must be aligned to 4 bytes). */
        /** @violates @ref Mcu[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!IF "$Type = '_PC'"!]Cfg[!ELSE!]_PBcfg[!ENDIF!]_c_REF_4 MISRA 2004 Required Rule 11.1, conversion from pointer to integer */
        /** @violates @ref Mcu[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!IF "$Type = '_PC'"!]Cfg[!ELSE!]_PBcfg[!ENDIF!]_c_REF_10 MISRA 2004 Required Rule 11.3, the cast is used to access a linker symbol */
        (Mcu_RamSizeType)[!"num:inttohex(McuRamSectionSize,8)"!]U,

        /* RAM default value. */
[!ENDCODE!]
        [!VAR "FirstByte" = "1"!]
        [!CODE!][!WS "8"!](uint64) ( [!ENDCODE!]
        [!FOR "i" = "0" TO "node:fallback(McuRamSectionWriteSize, 8) - 1"!][!//
            [!CODE!][!IF "num:i($FirstByte)=0"!] | [!ENDIF!][!VAR "FirstByte"="0"!]((uint64)[!"num:inttohex(McuRamDefaultValue, 2)"!]U << [!"num:i($i * 8)"!]U)[!ENDCODE!]
        [!ENDFOR!]
        [!CODE!] ),[!ENDCODE!]
[!CODE!][!CR!]
        /* RAM section write size (maximum allowed: 8). */
        (Mcu_RamWriteSizeType)[!"num:i(McuRamSectionWriteSize)"!]U

    }[!IF "$PCindex < $RamSector"!],[!ENDIF!] /* End of Mcu_Ram_Config[!"$Type"!][[!"@index"!]]. */
[!ENDCODE!]
            [!VAR "var"= "$var+1"!]
        [!ENDLOOP!][!//McuRamSectorSettingConf/*
        [!CODE!]
};
[!ENDCODE!]
        [!ENDIF!]
[!ENDNOCODE!]
[!ENDMACRO!][!//


[!MACRO "Mcu_Mode_Config","Type"!][!// 
[!NOCODE!]
    [!VAR "ConfigIndex" = "0"!]
    [!IF "num:i(count(McuModuleConfiguration/McuModeSettingConf/*))>0"!]
        [!VAR "Mode"= "num:i(count(McuModuleConfiguration/McuModeSettingConf/*))-1"!]
[!CODE!]/**
* @brief        Definition of MCU mode sections in the configuration structure.
* @details      Specifies the system behaviour during the selected target mode.
*               Configuration set by calling Mcu_SetMode() API.
*/
static const Mcu_ModeConfigType Mcu_aModeConfig[!"$Type"!][!"num:i(@index)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][[!"num:i(count(McuModuleConfiguration/McuModeSettingConf/*))"!]] = 
{
[!ENDCODE!]
    [!LOOP "McuModuleConfiguration/McuModeSettingConf/*"!]
        [!VAR "PCindex" = "@index"!]
[!CODE!]
    /* Start of Mcu_ModeConfig[[!"@index"!]]  */
    {
        /* The ID for Power Mode configuration. */
        (uint8)[!"num:i(McuMode)"!]U,

        /* Reversed */
        (uint8)0U
    }[!IF "$PCindex < $Mode"!],[!ENDIF!]
    /* end of Mcu_aModeConfig[!"$Type"!][!"num:i($ConfigIndex)"!][[!"@index"!]]. */
[!ENDCODE!]
        [!ENDLOOP!]
[!CODE!]
};
[!ENDCODE!]
    [!ENDIF!]
[!ENDNOCODE!]
[!ENDMACRO!][!//


[!MACRO "Mcu_Clock_Config", "Type"!][!//
[!NOCODE!]
    [!VAR "ConfigIndex" = "0"!]
[!CODE!]
#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief          Initialization clock data.
* @details        Static configuration realized by calling Mcu_InitClock() API.
*
*/
static const Mcu_ClockConfigType Mcu_aClockConfig[!"$Type"!][!"num:i($ConfigIndex)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][[!"num:i(count(McuModuleConfiguration/McuClockSettingConfig/*))"!]] =  
{
[!ENDCODE!]
        [!IF "num:i(count(McuModuleConfiguration/McuClockSettingConfig/*))>0"!]
            [!VAR "ClockConfigs"= "num:i(count(McuModuleConfiguration/McuClockSettingConfig/*))-1"!]
            [!LOOP "McuModuleConfiguration/McuClockSettingConfig/*"!]
                [!CODE!]
    /* Start of Mcu_ClockConfig[[!"@index"!]]. */
    {[!ENDCODE!]
                [!VAR "PCindex" = "@index"!]
[!CODE!]
        /* ID Clock Configuration. */
        (uint32)[!"num:i(McuClockSettingId)"!]U,

        /* safe_24m clock configuration. */
        {
            [!IF "ClkSafe24mEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafe24mSel='SAFE_XTAL_24M'"!]0[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafe24mDiv)"!]U
        },

        /* safe_8m clock configuration. */
        {
            [!IF "ClkSafe8mEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafe8mSel='SAFE_FAB_PLL_8M'"!]0[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafe8mDiv)"!]U
        },

        /* safe_r5f clock configuration. */
        {
            [!IF "ClkSafeR5fEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeR5fSel='SAFE_FAB_PLL_24M'"!]0[!ELSEIF "ClkSafeR5fSel='SAFE_FAB_PLL_600M'"!]1[!ELSEIF "ClkSafeR5fSel='SAFE_FAB_PLL_800M'"!]2[!ELSEIF "ClkSafeR5fSel='SAFE_RPLL_996M'"!]3[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeR5fDiv)"!]U
        },

        /* safe_qspi clock configuration. */
        {
            [!IF "ClkSafeQspiEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeQspiSel='SAFE_FAB_PLL_24M'"!]0[!ELSEIF "ClkSafeQspiSel='SAFE_FAB_PLL_200M'"!]1[!ELSEIF "ClkSafeQspiSel='SAFE_FAB_PLL_300M'"!]2[!ELSEIF "ClkSafeQspiSel='SAFE_FAB_PLL_400M'"!]3[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeQspiDiv)"!]U
        },

        /* safe_gpio clock configuration. */
        {
            [!IF "ClkSafeGpioEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeGpioSel='SAFE_FAKE_32K'"!]0[!ELSEIF "ClkSafeGpioSel='SAFE_XTAL_24M'"!]1[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeGpioDiv)"!]U
        },

        /* safe_tmr0 clock configuration. */
        {
            [!IF "ClkSafeTmr0En = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeTmr0Sel='SAFE_FAKE_32K'"!]0[!ELSEIF "ClkSafeTmr0Sel='SAFE_XTAL_24M'"!]1[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeTmr0Div)"!]U
        },

        /* safe_tmr1 clock configuration. */
        {
            [!IF "ClkSafeTmr1En = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeTmr1Sel='SAFE_FAKE_32K'"!]0[!ELSEIF "ClkSafeTmr1Sel='SAFE_XTAL_24M'"!]1[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeTmr1Div)"!]U
        },

        /* safe_wdt clock configuration. */
        {
            [!IF "ClkSafeWdtEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeWdtSel='SAFE_FAKE_32K'"!]0[!ELSEIF "ClkSafeWdtSel='SAFE_XTAL_24M'"!]1[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeWdtDiv)"!]U
        },

        /* safe_ser clock configuration. */
        {
            [!IF "ClkSafeSerEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeSerSel='SAFE_FAB_PLL_24M'"!]0[!ELSEIF "ClkSafeSerSel='SAFE_FAB_PLL_100M'"!]1[!ELSEIF "ClkSafeSerSel='SAFE_FAB_PLL_200M'"!]2[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeSerDiv)"!]U
        },

        /* safe_can_pe clock configuration. */
        {
            [!IF "ClkSafeCanPeEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeCanPeSel='SAFE_FAB_PLL_20M'"!]0[!ELSEIF "ClkSafeCanPeSel='SAFE_FAB_PLL_40M'"!]1[!ELSEIF "ClkSafeCanPeSel='SAFE_FAB_PLL_80M'"!]2[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeCanPeDiv)"!]U
        },

        /* safe_ephy_ref clock configuration. */
        {
            [!IF "ClkSafeEphyRefEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeEphyRefSel='SAFE_XTAL_24M'"!]0[!ELSEIF "ClkSafeEphyRefSel='SAFE_EPLL_25M'"!]1[!ELSEIF "ClkSafeEphyRefSel='SAFE_EPLL_50M'"!]2[!ELSEIF "ClkSafeEphyRefSel='SAFE_EPLL_125M'"!]3[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeEphyRefDiv)"!]U
        },

        /* safe_emac_ptp clock configuration. */
        {
            [!IF "ClkSafeEmacPtpEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeEmacPtpSel='SAFE_FAB_PLL_100M'"!]0[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeEmacPtpDiv)"!]U
        },

        /* safe_fosu clock configuration. */
        {
            [!IF "ClkSafeFosuEn = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            (uint8)[!IF "ClkSafeFosuSel='ROSC_CLK'"!]0[!ELSEIF "ClkSafeFosuSel='MAIN_XTAL_24M'"!]1[!ELSE!]0[!ENDIF!]U,
            (uint16)[!"num:i(ClkSafeFosuDiv)"!]U
        }
    }[!IF "$PCindex < $ClockConfigs"!],[!ENDIF!]         /* end of Mcu_ClockConfig[[!"@index"!]] */
[!ENDCODE!]
            [!ENDLOOP!][!//McuClockSettingConfig/*
[!CODE!]
};
#endif /* (MCU_INIT_CLOCK == STD_ON) */
[!ENDCODE!]
[!ENDIF!]
[!ENDNOCODE!]
[!ENDMACRO!][!// 


[!MACRO "Mcu_HwIPs_Config", "Type"!][!//
[!NOCODE!][!VAR "ConfigIndex" = "0"!]
[!CODE!]/**
* @brief          Initialization data for different hw IPs.
* @details        Static configuration realized at statup by calling Mcu_Init() API.
*
*/
static const Mcu_HwIPsConfigType Mcu_HwIPsConfig[!"$Type"!][!"num:i($ConfigIndex)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!] =
{
    (uint32)0
};[!ENDCODE!][!ENDNOCODE!]
[!ENDMACRO!][!// 


[!MACRO "Mcu_Config", "Type"!][!//
[!NOCODE!]
[!CODE!]
/**
* @brief          Initialization data for the MCU driver.
* @details        A pointer to such a structure is provided to the MCU initialization routines for configuration.
*
*/
/** @violates @ref Mcu[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!IF "$Type = '_PC'"!]Cfg[!ELSE!]_PBcfg[!ENDIF!]_c_REF_7 MISRA 2004 Required Rule 8.10, external linkage ... */
const Mcu_ConfigType [!IF "(IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile') and (variant:size() <= 1)"!]Mcu_PBCfgVariantPredefined[!ELSE!][!"as:name(McuModuleConfiguration)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!ENDIF!] =
{
#if (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
    /* Pointer to DEM error reporting configurations. */
    &Mcu_Dem_Config,
#endif

    /* Number of RAM Sections configurations. */
    (Mcu_RamSectionType)[!"num:i(count(McuModuleConfiguration/McuRamSectorSettingConf/*))"!]U,

    /* Number of Power Modes configurations. */
    (Mcu_ModeType)[!"num:i(count(McuModuleConfiguration/McuModeSettingConf/*))"!]U,

#if (MCU_INIT_CLOCK == STD_ON)
    /* Number of Clock Setting configurations. */
    (Mcu_ClockType)[!"num:i(count(McuModuleConfiguration/McuClockSettingConfig/*))"!]U,
#endif /* (MCU_INIT_CLOCK == STD_ON) */

#ifndef MCU_MAX_NORAMCONFIGS
    /* Pointer to RAM Section configurations. */
    [!IF "num:i(count(McuModuleConfiguration/McuRamSectorSettingConf/*))>0"!]&Mcu_aRamConfig[!"$Type"!][!"num:i(@index)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],[!ELSE!](NULL_PTR),[!ENDIF!]
#endif

    /* Pointer to Power Mode configurations. */
    [!IF "num:i(count(McuModuleConfiguration/McuModeSettingConf/*))>0"!]&Mcu_aModeConfig[!"$Type"!][!"num:i(@index)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],[!ELSE!](NULL_PTR),[!ENDIF!]

#if (MCU_INIT_CLOCK == STD_ON)
    /* Pointer to Clock configurations. */
    [!IF "num:i(count(McuModuleConfiguration/McuClockSettingConfig/*))>0"!]&Mcu_aClockConfig[!"$Type"!][!"num:i(@index)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],[!ELSE!](NULL_PTR),[!ENDIF!]
#endif /* (MCU_INIT_CLOCK == STD_ON) */

    /* Pointer to Low Level Mcu driver configuration. */
    &Mcu_HwIPsConfig[!"$Type"!][!"num:i(@index)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]
};
[!ENDCODE!]
[!ENDNOCODE!]
[!ENDMACRO!][!// 

[!ENDNOCODE!]
