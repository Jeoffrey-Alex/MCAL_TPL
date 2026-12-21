/*
 *   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
 *       Copyright 2019-2024 AXERA.
 *   All Rights Reserved.
 */

/* 2 MB of MCU Domain OCM is split as shown below */
/*SBL               Start   200000    */
/*                  End     23FFFF    */
/*APP Sigunature    Start   240000    */
/*                  End     2405FF    */
/*APP               Start   240600    */
/*                  End     3FFFFF    */

/* 5 MB of MCU Domain DDR is split as shown below */
/*SHARE MEMORY      Start   0x40000000 */
/*                  End     0x400FFFFF */
/*APP DDR           Start   0x40100000 */
/*                  End     0x404FFFFF */

/*       Stack Sizes for various modes       */
__SVC_STACK_SIZE    = 0x6000; /* for Supervisor mode  */
__IRQ_STACK_SIZE   = 0x1800; /* for IRQ mode  */
__USER_STACK_SIZE  = 0x200; /* for System/User mode  */
__FIQ_STACK_SIZE   = 0x200; /* for FIQ mode  */
__ABORT_STACK_SIZE = 0x200; /* for Abort mode  */
__UNDEFINED_STACK_SIZE = 0x100; /* for Undefined mode  */

__tcmb_start = ORIGIN(MCU_TCMB);
__tcmb_end = ORIGIN(MCU_TCMB) + LENGTH(MCU_TCMB);

#ifdef HSM_LRAM_RESERVED
#define OCM_LENGTH 0x1bea00
#else
#define OCM_LENGTH 0x1bfa00
#endif

MEMORY
{
	/*=================== MCU Local View ========================*/
	VECTORS0        : ORIGIN = 0x00000000 LENGTH = 0x100  /* vector table in TCMA */
    MCU_TCMA       : ORIGIN = 0x00000100 LENGTH = 0x7F00 /* In split mode, each core has 32K of TCMB. In Lockstep mode, There's 64K of space available */
    MCU_TCMB       : ORIGIN = 0x00010000 LENGTH = 0x8000 /* In split mode, each core has 32K of TCMA. In Lockstep mode, There's 64K of space available */


    /*==================== MCU0 SoC View =========================*/
    MCU0_ATCM       : ORIGIN = 0x440000 LENGTH = 0x8000
    MCU0_BTCM       : ORIGIN = 0x450000 LENGTH = 0x8000

	/*==================== MCU1 SoC View =========================*/
    MCU1_ATCM       : ORIGIN = 0x480000 LENGTH = 0x8000
    MCU1_BTCM       : ORIGIN = 0x490000 LENGTH = 0x8000

	/*==================== OCM =========================*/
	    OCM             : ORIGIN = 0x240600 LENGTH = OCM_LENGTH
#ifdef HSM_LRAM_RESERVED
	    HSM_OCM         : ORIGIN = 0x3FF000 LENGTH = 0x1000
#endif

	/*==================== DDR =========================*/
	DDR_SHARE_MEM   : ORIGIN = 0x40000000 LENGTH = 0x100000 /* length = 1M  */
    DDR_APP         : ORIGIN = 0x40100000 LENGTH = 0x400000 /* length = 4M */
}

OUTPUT_FORMAT("elf32-littlearm", "elf32-littlearm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)
SECTIONS
{
	.text      :
	{
		__start = .;
		__vectors_start = .;
		*(.vectors)
		__vectors_end = .;
		CPUDIR/start.o	(.text*)
		*(.text*)
	} > OCM

	. = ALIGN(4);
	.rodata : { *(SORT_BY_ALIGNMENT(.rodata*)) } > OCM

	. = ALIGN(4);
	.data : { *(SORT_BY_ALIGNMENT(.data*)) } > OCM


	. = ALIGN(4);
	__image_copy_end = .;

	.end :
	{
		*(.__end)
	}

	_image_binary_end = .;

	.bss :
	{
		. = ALIGN(4);
		__bss_start = .;
		*(.bss*)
		*(COMMON)
		. = ALIGN(4);
		__bss_end = .;
	} > OCM

#ifdef HSM_LRAM_RESERVED
	.crypto_hsm_protected_bss (NOLOAD) : ALIGN(0x1000)
	{
		*(.crypto_hsm_protected_bss*)
	} > HSM_OCM
#endif

	. = ORIGIN(MCU_TCMB); /* Locate at the orinin of the MCU_TCMB */
	.SvcStack :
	{
		. = ALIGN(4);
		__svc_stack_end = .;
		. = . + __SVC_STACK_SIZE;
		__svc_stack_start = .;
	} > MCU_TCMB

	 .IrqStack :
	{
	    . = ALIGN(4);
		__irq_stack_end = .;
	    . = . + __IRQ_STACK_SIZE;
		__irq_stack_start = .;
	} > MCU_TCMB

	.UserStack :
	{
	    . = ALIGN(4);
		__user_stack_end = .;
	    . = . + __USER_STACK_SIZE;
		__user_stack_start = .;
	} > MCU_TCMB

	.FiqStack :
	{
	    . = ALIGN(4);
		__fiq_stack_end = .;
	    . = . + __FIQ_STACK_SIZE;
		__fiq_stack_start = .;
	} > MCU_TCMB

	.AbortStack :
	{
	    . = ALIGN(4);
		__abort_stack_end = .;
	    . = . + __ABORT_STACK_SIZE;
		__abort_stack_start = .;
	} > MCU_TCMB

	.UndefinedStack :
	{
	    . = ALIGN(4);
		__undefined_stack_end = .;
	    . = . + __UNDEFINED_STACK_SIZE;
		__undefined_stack_start = .;
	} > MCU_TCMB
}

SECTIONS
{
	.share_memory :
	{
		KEEP(*(.share_memory))
	} > DDR_SHARE_MEM

	.ddr_text : { *(SORT_BY_ALIGNMENT(.ddr_text*)) } > DDR_APP

	. = ALIGN(4);
	.ddr_rodata : { *(SORT_BY_ALIGNMENT(.ddr_rodata*)) } > DDR_APP

	. = ALIGN(4);
	.ddr_data : { *(SORT_BY_ALIGNMENT(.ddr_data*)) } > DDR_APP

	.ddr_bss :
	{
		. = ALIGN(4);
		__bss_ddr_start = .;
		*(.ddr_bss*)
		. = ALIGN(4);
		__bss_ddr_end = .;
	} > DDR_APP

}
