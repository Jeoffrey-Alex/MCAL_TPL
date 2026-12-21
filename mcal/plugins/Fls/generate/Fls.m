[!AUTOSPACING!]
[!NOCODE!][!//
/**
  @file    Fls.m
  @version 1.0.0

  @brief   AUTOSAR Fls - File used by the C generation templates.
  @details This file contains macros used by the C generation templates.
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FLS
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
[!// MACRO for creating the mapping between hardware channels and logical channels

[!MACRO "FLS_CHECK_GPIO_CS_VALID"!]
[!NOCODE!]
[!SELECT "FlsConfigSet"!][!//
    [!VAR "CsGpio" = "(node:value(FlsCsGpioGroup) - 1) * 32 + node:value(FlsCsGpioOffset)"!][!//
    [!SELECT "/AUTOSAR/TOP-LEVEL-PACKAGES/Port/ELEMENTS/Port/PortConfigSet"!][!//
    [!LOOP "PortContainer/*"!][!//
        [!SELECT "PortPin"!][!//
        [!LOOP "./*"!][!//
            [!SELECT "node:current()"!] [!//
            [!IF "num:i($CsGpio) = num:i(PortPinId)"!]
                [!IF "node:value(PortPinInitialMode)!='GPIO' or node:value(PortPinDirection)!='PORT_PIN_OUT'"!]
                    [!ERROR "FlsConfigSet CS error: Please config cs-pin as gpio-output mode in PORT module"!]
                [!ENDIF!][!//
                [!IF "node:value(PortPinLevelValue)!='PORT_PIN_LEVEL_HIGH'"!]
                    [!ERROR "FlsConfigSet CS error: Please config cs-pin as high level mode in PORT module"!]
                [!ENDIF!][!//
            [!ENDIF!][!//
            [!ENDSELECT!][!//
        [!ENDLOOP!][!//
        [!ENDSELECT!][!//
    [!ENDLOOP!][!//
    [!ENDSELECT!][!//
[!ENDSELECT!][!//
[!ENDNOCODE!]
[!ENDMACRO!]

[!MACRO "FLS_CHECK_FLASH_TYPE_VALID"!]
[!NOCODE!]
[!SELECT "FlsConfigSet"!][!//
	[!IF "node:value(FlsTypeSelect)='FLS_FLASH_SAFETY_NOR' or node:value(FlsTypeSelect)='FLS_FLASH_NOR'"!]
		[!IF "node:value(FlsChipSelect)='W35N01JW_NANDRFLASH_CHIP' or node:value(FlsChipSelect)='W35N04JW_NANDRFLASH_CHIP' or node:value(FlsChipSelect)='W25N02KW_NANDRFLASH_CHIP' or node:value(FlsChipSelect)='GD5F4G_NANDRFLASH_CHIP' or node:value(FlsChipSelect)='GD5F2GQ5RE_NANDRFLASH_CHIP' or node:value(FlsChipSelect)='DS35M4GB_NANDRFLASH_CHIP' or node:value(FlsChipSelect)='F35UQB004G_NANDRFLASH_CHIP'"!]
			[!ERROR "FlsConfigSet FlsChipSelect error: The flash type and flash chip do not match."!]
		[!ENDIF!][!//
	[!ELSE!][!//
		[!IF "node:value(FlsChipSelect)='W25Q128_NORFLASH_CHIP' or node:value(FlsChipSelect)='GD25F64F_NORFLASH_CHIP' or node:value(FlsChipSelect)='GD25LQ64_NORFLASH_CHIP' or node:value(FlsChipSelect)='EN25QH32_NORFLASH_CHIP' or node:value(FlsChipSelect)='W25Q64JV_NORFLASH_CHIP'"!]
			[!ERROR "FlsConfigSet FlsChipSelect error: The flash type and flash chip do not match."!]
		[!ENDIF!][!//
	[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDNOCODE!]
[!ENDMACRO!]

[!MACRO "FLS_CHECK_CHIP_INFO_VALID"!]
[!NOCODE!]
[!SELECT "FlsConfigSet"!][!//
	[!IF "node:value(FlsCustomBlockEraseEnable)='true'"!]
		[!VAR "EraseSize" = "node:value(FlsCustomBlockEraseSize)"!][!//
	[!ELSE!][!//
		[!VAR "EraseSize" = "'4096'"!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='W25Q128_NORFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use W25Q128_NORFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsSectorSize) != $EraseSize"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsSectorSize must be set to 4096 or FlsCustomBlockEraseSize(FlsCustomBlockEraseEnable is set) when Use W25Q128_NORFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='GD25F64F_NORFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use GD25F64F_NORFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsSectorSize) != $EraseSize"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsSectorSize must be set to 4096 or FlsCustomBlockEraseSize(FlsCustomBlockEraseEnable is set) when Use GD25F64F_NORFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='GD25LQ64_NORFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use GD25LQ64_NORFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsSectorSize) != $EraseSize"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsSectorSize must be set to 4096 or FlsCustomBlockEraseSize(FlsCustomBlockEraseEnable is set) when Use GD25LQ64_NORFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='EN25QH32_NORFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use EN25QH32_NORFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsSectorSize) != $EraseSize"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsSectorSize must be set to 4096 or FlsCustomBlockEraseSize(FlsCustomBlockEraseEnable is set) when Use EN25QH32_NORFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='W25Q64JV_NORFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use W25Q64JV_NORFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsSectorSize) != $EraseSize"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsSectorSize must be set to 4096 or FlsCustomBlockEraseSize(FlsCustomBlockEraseEnable is set) when Use W25Q64JV_NORFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='W35N01JW_NANDRFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_QUAD'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_QUAD when Use W35N01JW_NANDRFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsPageSize) != '4096' or node:value(FlsSectorSize) != '262144'"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsPageSize must be set to 4096 or FlsSectorSize must be set to 262144 when Use W35N01JW_NANDRFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='W35N04JW_NANDRFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_QUAD'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_QUAD when Use W35N04JW_NANDRFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsPageSize) != '4096' or node:value(FlsSectorSize) != '262144'"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsPageSize must be set to 4096 or FlsSectorSize must be set to 262144 when Use W35N04JW_NANDRFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='W25N02KW_NANDRFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use W25N02KW_NANDRFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsPageSize) != '2048' or node:value(FlsSectorSize) != '131072'"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsPageSize must be set to 2048 or FlsSectorSize must be set to 131072 when Use W25N02KW_NANDRFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='GD5F4G_NANDRFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use GD5F4G_NANDRFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsPageSize) != '2048' or node:value(FlsSectorSize) != '131072'"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsPageSize must be set to 2048 or FlsSectorSize must be set to 131072 when Use GD5F4G_NANDRFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='GD5F2GQ5RE_NANDRFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use GD5F2GQ5RE_NANDRFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsPageSize) != '2048' or node:value(FlsSectorSize) != '131072'"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsPageSize must be set to 2048 or FlsSectorSize must be set to 131072 when Use GD5F2GQ5RE_NANDRFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='DS35M4GB_NANDRFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use DS35M4GB_NANDRFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsPageSize) != '2048' or node:value(FlsSectorSize) != '131072'"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsPageSize must be set to 2048 or FlsSectorSize must be set to 131072 when Use DS35M4GB_NANDRFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
	[!IF "node:value(FlsChipSelect)='F35UQB004G_NANDRFLASH_CHIP'"!]
		[!IF "node:value(FlsXferLines) = 'FLS_XFER_LINES_DUAL' or node:value(FlsXferLines) = 'FLS_XFER_LINES_OCTAL'"!]
			[!ERROR "FlsConfigSet FlsXferLines error:FlsXferLines not support FLS_XFER_LINES_DUAL or FLS_XFER_LINES_OCTAL when Use F35UQB004G_NANDRFLASH_CHIP."!]
		[!ENDIF!][!//
		[!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsPageSize) != '4096' or node:value(FlsSectorSize) != '262144'"!]
				[!ERROR "FlsConfigSet FlsSector error:FlsPageSize must be set to 4096 or FlsSectorSize must be set to 262144 when Use F35UQB004G_NANDRFLASH_CHIP."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDNOCODE!]
[!ENDMACRO!]

[!MACRO "FLS_CHECK_FLASH_REF_FREQ_VALID"!]
[!NOCODE!]
[!SELECT "FlsConfigSet"!][!//
	[!SELECT "node:ref(QspiClkSrcRef)"!][!//
		[!VAR "RefFrequency" = "McuClockReferencePointFrequency"!][!//
	[!ENDSELECT!][!//
	[!VAR "QspiFrequency" = "node:value(FlsClkSpeed)"!][!//
	[!IF "num:i($QspiFrequency) <= 0"!]
	    [!ERROR "FlsConfigSet FlsClkSpeed error: The value must be greater than 0."!]
	[!ELSEIF "(num:i($RefFrequency) < 4 * num:i($QspiFrequency))"!]
	    [!ERROR "FlsConfigSet FlsClkSpeed & QspiClkSrcRef error: The frequency of QspiClkSrcRef must be at least four times the value of FlsClkSpeed."!]
	[!ENDIF!]
	[!IF "node:value(FlsOspiClkSrc)='CLK_FLASH_OSPI_SEL_PLL_24M' and (4 * num:i($QspiFrequency) > 24000000)"!]
	    [!ERROR "FlsConfigSet FlsClkSpeed & FlsOspiClkSrc error: The frequency of FlsOspiClkSrc must be at least four times the value of FlsClkSpeed."!]
	[!ENDIF!]
    [!IF "node:value(FlsOspiClkSrc)='CLK_FLASH_OSPI_SEL_PLL_400M' and (4 * num:i($QspiFrequency) > 400000000)"!]
	    [!ERROR "FlsConfigSet FlsClkSpeed & FlsOspiClkSrc error: The frequency of FlsOspiClkSrc must be at least four times the value of FlsClkSpeed."!]
	[!ENDIF!]
    [!IF "node:value(FlsOspiClkSrc)='CLK_FLASH_OSPI_SEL_PLL_600M' and (4 * num:i($QspiFrequency) > 600000000)"!]
	    [!ERROR "FlsConfigSet FlsClkSpeed & FlsOspiClkSrc error: The frequency of FlsOspiClkSrc must be at least four times the value of FlsClkSpeed."!]
	[!ENDIF!]
    [!IF "node:value(FlsOspiClkSrc)='CLK_FLASH_OSPI_SEL_PLL_800M' and (4 * num:i($QspiFrequency) > 800000000)"!]
	    [!ERROR "FlsConfigSet FlsClkSpeed & FlsOspiClkSrc error: The frequency of FlsOspiClkSrc must be at least four times the value of FlsClkSpeed."!]
	[!ENDIF!]
[!ENDSELECT!][!//
[!ENDNOCODE!]
[!ENDMACRO!]

[!MACRO "FLS_CHECK_SKIP_BAD_BLOCK_VALID"!]
[!NOCODE!]
[!SELECT "FlsConfigSet"!][!//
	[!IF "node:value(FlsSkipBadBlock) = 'false'"!]
	    [!LOOP "FlsSectorList/FlsSector/*"!][!//
			[!IF "node:value(FlsSpareSectors) != '0'"!]
				[!ERROR "FlsConfigSet FlsSpareSectors error: When FlsSkipBadBlock is not enabled, FlsSpareSectors must be set to 0."!]
			[!ENDIF!][!//
		[!ENDLOOP!][!//
	[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDNOCODE!]
[!ENDMACRO!]
[!ENDNOCODE!][!//