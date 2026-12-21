/*
 * armboot - Startup Code for OMAP3530/ARM Cortex CPU-core
 *
 *   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
 *       Copyright 2019-2024 AXERA.
 *   All Rights Reserved.
 */

#include "common_spl.h"

/*************************************************************************
 *
 * CLEAR_TCMB
 *
 *
 *************************************************************************/
.macro CLEAR_TCMB
	ldr	r0, =__tcmb_start
	ldr	r1, =__tcmb_end
	mov	r2, #0x00000000
cltcm_l:cmp	r0, r1
	strlo	r2, [r0]
	addlo	r0, r0, #4
	blo	cltcm_l
.endm

/*************************************************************************
 *
 * Startup Code (reset vector)
 *
 * Do important init only if we don't start from memory!
 * Setup memory and board specific bits prior to relocation.
 * Relocate armboot to ram. Setup stack.
 *
 *************************************************************************/

	.globl	reset

reset:
	mrc	p15, 0, r0, c1, c0, 0	@ Read CP15 SCTLR Register
	bic	r0, #CR_C				@ Dcache disable
	bic	r0, #CR_I				@ Icache disable
	bic	r0, #CR_M				@ MPU disable
	bic	r0, #CR_A				@ Alignment abort disable
	mcr	p15, 0, r0, c1, c0, 0	@ Write CP15 SCTLR Register

	/*
	 * disable interrupts (FIQ and IRQ), also set the cpu to SVC32 mode,
	 * except if in HYP mode already
	 */
	mrs	r0, cpsr
	orr	r0, r0, #0xc0			@ disable FIQ and IRQ
	msr	cpsr,r0
	and	r1, r0, #0x1f			@ mask mode bits
	teq	r1, #0x1a				@ test for HYP mode
	bicne	r0, r0, #0x1f		@ clear all mode bits
	orrne	r0, r0, #0x13		@ set SVC mode
	msr	cpsr,r0

	/*
	* Setup vector:
	*/
	/* Set V=0 in CP15 SCTLR register - for VBAR to point to vector */
	mrc	p15, 0, r0, c1, c0, 0	@ Read CP15 SCTLR Register
	bic	r0, #CR_V		@ V = 0
	mcr	p15, 0, r0, c1, c0, 0	@ Write CP15 SCTLR Register

	CLEAR_TCMB
	bl	_main




