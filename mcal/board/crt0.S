/*
 *  crt0 - C-runtime startup Code for M57
 *
 *   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
 *       Copyright 2019-2024 AXERA.
 *   All Rights Reserved.
 */

#include "common_spl.h"

.type CLEAR_BSS, %function
CLEAR_BSS:
	ldr	r0, =__bss_start	/* this is auto-relocated! */
	ldr	r1, =__bss_end		/* this is auto-relocated! */
	mov	r2, #0x00000000		/* prepare zero to clear BSS */
clbss_l:cmp	r0, r1			/* while not at end of BSS */
	strlo	r2, [r0]		/* clear 32-bit BSS word */
	addlo	r0, r0, #4		/* move to next */
	blo	clbss_l
	ldr	r0, =__bss_ddr_start/* this is auto-relocated! */
	ldr	r1, =__bss_ddr_end	/* this is auto-relocated! */
	mov	r2, #0x00000000		/* prepare zero to clear BSS */
clbss_2:cmp	r0, r1			/* while not at end of BSS */
	strlo	r2, [r0]		/* clear 32-bit BSS word */
	addlo	r0, r0, #4		/* move to next */
	blo	clbss_2
	bx lr

.type RELOC_VECTORS, %function
RELOC_VECTORS:
	ldr	r0, =__vectors_start	/* this is auto-relocated! */
	ldr	r1, =__vectors_end		/* this is auto-relocated! */
rvect_l:cmp	r0, r1
	bhs rvect_e
	ldr	r3, [r0]
	str r3, [r2]
	add	r0, r0, #4
	add	r2, r2, #4
	b	rvect_l
rvect_e:
	bx lr


/*
 * entry point of crt0 sequence
 */


ENTRY(_main)
/*
 * Set up initial C runtime environment.
 */
	/* SETUP PRIVILEGED AND USER MODE ACCESS TO COPROCESSORS
	* 10 AND 11, REQUIRED TO ENABLE NEON/VFP
	* COPROCESSOR ACCESS CONTROL REG
	* BITS [23:22] - CP11, [21:20] - CP10
	* SET TO 0b11 TO ENABLE USER AND PRIV MODE ACCESS
	*/
	MRC      p15,#0x0,r0,c1,c0,#2
    MOV      r3,#0xf00000
	ORR      r0,r0,r3
    MCR      p15,#0x0,r0,c1,c0,#2

	/* SET THE EN BIT, FPEXC[30] TO ENABLE NEON AND VFP */
	MOV      r0,#0x40000000
    FMXR     FPEXC,r0

	mrs	r0, cpsr
	bic	r0, r0, #0x1f		@ clear all mode bits
	orr	r0, r0, #0x1f		@ set System mode
	msr	cpsr_cf,r0
	ldr	sp, =__user_stack_start

	mrs	r0, cpsr
	bic	r0, r0, #0x1f		@ clear all mode bits
	orr	r0, r0, #0x11		@ set Fiq mode
	msr	cpsr_cf,r0
	ldr	sp, =__fiq_stack_start

	mrs	r0, cpsr
	bic	r0, r0, #0x1f		@ clear all mode bits
	orr	r0, r0, #0x12		@ set IRQ mode
	msr	cpsr_cf,r0
	ldr	sp, =__irq_stack_start

	mrs	r0, cpsr
	bic	r0, r0, #0x1f		@ clear all mode bits
	orr	r0, r0, #0x17		@ set Abort mode
	msr	cpsr_cf,r0
	ldr	sp, =__abort_stack_start

	mrs	r0, cpsr
	bic	r0, r0, #0x1f		@ clear all mode bits
	orr	r0, r0, #0x1b		@ set Undefined mode
	msr	cpsr_cf,r0
	ldr	sp, =__undefined_stack_start

	mrs	r0, cpsr
	bic	r0, r0, #0x1f		@ clear all mode bits
	orr	r0, r0, #0x13		@ set SVC mode
	msr	cpsr_cf,r0
	ldr	r0, =__svc_stack_start
	bic	r0, r0, #7	/* 8-byte alignment for ABI compliance */
	mov	sp, r0
	DMB
	MRC p15, #0, r0, c0, c0, #5             // Read MPIDR
	AND r0, r0, #0xFF      // Read Core ID
	CMP r0, #1
	BEQ skip_core0_call
	bl  CLEAR_BSS
	ldr	r2, =(CONFIG_TCMA_CORE0_ADDR) //load core0 vector
	bl  RELOC_VECTORS
	ldr	r2, =(CONFIG_TCMA_CORE1_ADDR) //load core1 vector
	movw r0, #0xF0D0
	movt r0, #0x006C
	ldr r1, [r0]
	tst r1, #0x10000				// if in split mode
	blne RELOC_VECTORS

skip_core0_call:
	bl	chip_mpu_init
	bl	main

ENDPROC(_main)
