/**
 *   @file    Irq.c
 *   @implements        Irq_HLD_unit
 *   @version 1.0.0
 *
 *   @brief   AUTOSAR Irq high level code.
 *   @details This file contains the Autosar Irq driver high level code.
 *
 *   @addtogroup Irq_MODULE
 *   @{
 */
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : GIC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifdef __cplusplus
extern "C"{
#endif
/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Irq_Reg_Gic.h"
#include "Irq.h"
#include "StdRegMacros.h"
#include "McalLib.h"
#include "core.h"
/*******************************************************************************
**                      Private Object Like Macro Definitions                 **
*******************************************************************************/
#define writel(value, address)	REG_WRITE32(address, value)
#define readl(address)			REG_READ32(address)
#define gic_data_dist_base(d)	((d)->raw_dist_base)
#define gic_data_cpu_base(d)	((d)->raw_cpu_base)

/*=================================================================================================
*                                      LOCAL VARIABLES
=================================================================================================*/
#define IRQ_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Irq_MemMap.h"

static struct gic_chip_data gic_data[2];

#define IRQ_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Irq_MemMap.h"

static void (*g_irqvector[MAX_NUM_IRQVECTOR])(void);

#define IRQ_START_SEC_CODE
#include "Irq_MemMap.h"

/*=================================================================================================
*                                       LOCAL FUNCTIONS
=================================================================================================*/

static Std_ReturnType gic_dist_init(struct gic_chip_data *gic)
{
	uint32 gic_irqs = 0;
	void  *base = NULL_PTR;
	uint32 cpumask = 0, i = 0;

	if(NULL_PTR == gic) {
		return (Std_ReturnType)E_NOT_OK;
	}

	gic_irqs = gic->gic_irqs;
	base = gic_data_dist_base(gic);
	if(NULL_PTR == base) {
		return (Std_ReturnType)E_NOT_OK;
	}

	/* [GIC Distributor write]: GICD_CTLR = 0x0 Closes group 0/1 Pending to interrupt forwarding from distributor to CPU interfaces */
	writel(GICD_DISABLE, (uint32)base); /* GIC_DIST_CTRL */

	/* [GIC distributor write]: GICD_ITARGETSRn = cpumask Set the list of forwarding cores for all IRQs (SPI only) : Actually read cpumask = 0x01010101, that is, all SPI interrupt forwarding core lists only have the current Core0 */
	cpumask = (CPUMASK_CPU0<<24U) | (CPUMASK_CPU0<<16U) | (CPUMASK_CPU0<<8U) | CPUMASK_CPU0;
	for (i = 32U; i < gic_irqs; i += 4U) {
		writel(cpumask, (uint32)base + GIC_DIST_TARGET + i * 4U / 4U);
	}

	/* [GIC distributor write]: GICD_ICFGRn = 0 Sets all IRQ(SPI only) interrupts to be level sensitive */
	/* Set all global interrupts to be level triggered, active low. */
	for (i = 32U; i < gic_irqs; i += 16U) {
	    writel(GICD_INT_ACTLOW_LVLTRIG, (uint32)base + GIC_DIST_CONFIG + i / 4U);
	}

	/* [GIC distributor write]: GICD_IPRIORITYRn = 0xa0a0a0a0 Set the priority of all IRQ(SPI only) 8-bit interrupt = 0xa0 = 160 */
	/* Set priority on all global interrupts */
	for (i = 32U; i < gic_irqs; i += 4U) {
	    writel(GICD_INT_DEF_PRI_X4, (uint32)base + GIC_DIST_PRI + i);
	}

	/* [GIC distributor write]: GICD_ICACTIVERn = 0xffffffff All IRQs (SPI only) clear their own Active state, this register is used to save and restore GIC state */
	/* [GIC distributor write]: GICD_ICENABLERn = 0xffffffff All IRQs (SPI only) prohibit forwarding from the distributor to the CPU interface */
	/* Deactivate and disable all SPIs. */
	/* Leave the PPI and SGIs alone as they are in the redistributor registers on GICv3.*/
	for (i = 32U; i < gic_irqs; i += 32U) {
	    writel(GICD_INT_EN_CLR_X32, (uint32)base + GIC_DIST_ACTIVE_CLEAR + i / 8U);
	    writel(GICD_INT_EN_CLR_X32, (uint32)base + GIC_DIST_ENABLE_CLEAR + i / 8U);
	}

	/* [GIC Distributor write]: GICD_CTLR = 0x1 Enables group 0 Pending to interrupt forwarding from distributor to CPU interfaces. Group 0 is non-secure by default and group 1 is not */
	writel(GICD_ENABLE, (uint32)base); /* GIC_DIST_CTRL */

	return (Std_ReturnType)E_OK;
}

static Std_ReturnType gic_cpu_init(struct gic_chip_data *gic)
{
	void  *dist_base = NULL_PTR;
	void  *cpu_base  = NULL_PTR;
	uint32 i = 0, bypass = 0;

	if(NULL_PTR == gic) {
		return (Std_ReturnType)E_NOT_OK;
	}

	dist_base = gic_data_dist_base(gic);
	cpu_base  = gic_data_cpu_base(gic);
	if(NULL_PTR == dist_base || NULL_PTR == cpu_base) {
		return (Std_ReturnType)E_NOT_OK;
	}

	/* [GIC distributor write]: GICD_ICACTIVERn = 0xffffffff All IRQs (SGI PPI only) clear their Active state, this register is used to save and restore GIC state */
    /* [GIC distributor write]: GICD_ICENABLERn = 0xffffffff All IRQs (SGI PPI only) prohibit forwarding from the distributor to the CPU interface */
	writel(GICD_INT_EN_CLR_X32, (uint32)dist_base + GIC_DIST_ACTIVE_CLEAR);
	writel(GICD_INT_EN_CLR_X32, (uint32)dist_base + GIC_DIST_ENABLE_CLEAR);

	/* [GIC distributor write]: GICD_IPRIORITYRn = 0xa0a0a0a0 Set the priority of all IRQ(SGI PPI only) 8-bit interrupt to 0xa0 = 160 */
	for (i = 0U; i < 32U; i += 4U) {
		writel(GICD_INT_DEF_PRI_X4, (uint32)dist_base + GIC_DIST_PRI + i * 4U / 4U);
	}


	/* [GIC CPU interface write]: GICC_PMR = 0xf0 Interrupt priority filter = 0xf0 = 240, only interrupts with higher priority
	 (the higher the priority, the lower the priority value) in this register will send a signal to the processor */
	writel(GICC_INT_PRI_THRESHOLD, (uint32)cpu_base + GIC_CPU_PRIMASK);

	/* [GIC CPU interface write]: GICC_APR0 = 0x0 Set group 0 Active priority = 0
	(they support retention and recovery of Active priority in power management implementations) */
	for (i = 0U; i < 4U; i++)  {
		writel(0U, (uint32)cpu_base + GIC_CPU_ACTIVEPRIO + i * 4U);
	}

	/*[GIC CPU interface write]: GICC_CTLR BIT0=1 Enable interrupt forwarding of group 0: from CPU interfaces to connection Core. Group 0 is non-secure by default */
	bypass = readl((uint32)cpu_base); /* GIC_CPU_CTRL */
	bypass &= GICC_DIS_BYPASS_MASK;  // &= 0x1e0 , GICC_ENABLE  0x1
	writel(bypass | GICC_ENABLE, (uint32)cpu_base);  /* GIC_CPU_CTRL */

	return (Std_ReturnType)E_OK;
}

static Std_ReturnType gic_of_init(void)
{
	struct gic_chip_data *gic = NULL_PTR;
	uint32 gic_irqs = 0;
	Std_ReturnType ret = 0;

	if(Core_ID_0 == Mcal_GetCoreID())
	{
		gic = &gic_data[0];
		gic->raw_dist_base = (void *)CONFIG_GIC0_DIST_ADDR;
		gic->raw_cpu_base  = (void *)CONFIG_GIC0_CPU_ADDR;
	} else if(Core_ID_1 == Mcal_GetCoreID())
	{
		gic = &gic_data[1];
		gic->raw_dist_base = (void *)CONFIG_GIC1_DIST_ADDR;
		gic->raw_cpu_base  = (void *)CONFIG_GIC1_CPU_ADDR;
	} else
	{
		return (Std_ReturnType)E_NOT_OK;
	}

	/* Read GICD_TYPER ITLinesNumber to calculate the maximum number of interrupt ids which = 32*(GICD_TYPER ITLinesNumber + 1) */
	gic_irqs = readl((uint32)gic_data_dist_base(gic) + GIC_DIST_CTR) & 0x1fU;
	gic->gic_irqs = (gic_irqs + 1U) * 32U;

	ret = gic_dist_init(gic);
	if((Std_ReturnType)E_OK != ret) {
		return (Std_ReturnType)E_NOT_OK;
	}

	ret = gic_cpu_init(gic);
	if((Std_ReturnType)E_OK != ret) {
		return (Std_ReturnType)E_NOT_OK;
	}

	return (Std_ReturnType)E_OK;
}

/*=================================================================================================
*                                       GLOBAL FUNCTIONS
=================================================================================================*/
/**
* @brief          GIC Init.
* @details        Initialize GIC configurations and enable interruption.
*
* @param[in]     none
*
* @return                     Returns the result of the initialization as
*                             @p E_NOT_OK or @p E_OK.
* @retval E_NOT_OK            Gic initialization succeeded.
* @retval E_OK                Gic initialization failed.
*
*
* @api
*/
Std_ReturnType Irq_Init(void)
{
	Std_ReturnType ret = (Std_ReturnType)E_OK;

	ret = gic_of_init();
	if((Std_ReturnType)E_OK != ret) {
		return (Std_ReturnType)E_NOT_OK;
	}

	local_irq_enable();

	return (Std_ReturnType)E_OK;
}

/**
* @brief          Irq_Request.
* @details        Register interrupt handlers for Gic.
*
* @param[in]     irq_num: interrupt number
*				 irq_handler: interrupt handlers function
*
* @return                     Returns the result of Register
*                             @p E_NOT_OK or @p E_OK.
* @retval E_NOT_OK            succeeded.
* @retval E_OK                failed.
*
* @api
*/
Std_ReturnType Irq_Request(uint32 irq_num, void (*irq_handler)(void))
{
	uint32 irq = irq_num + 32U;

	if (irq < 32U || irq > MAX_NUM_IRQVECTOR) {
		return (Std_ReturnType)E_NOT_OK;
	}

	if (NULL_PTR == irq_handler) {
		return (Std_ReturnType)E_NOT_OK;
	}

    g_irqvector[irq] = irq_handler;
    return (Std_ReturnType)E_OK;
}

/**
* @brief          Irq_Free.
* @details        Free the interrupt handlers for Gic.
*
* @param[in]     irq_num: interrupt number
*
* @return                     Returns the result of free
*                             @p E_NOT_OK or @p E_OK.
* @retval E_NOT_OK            succeeded.
* @retval E_OK                failed.
*
* @api
*/
Std_ReturnType Irq_Free(uint32 irq_num)
{
	uint32 irq = irq_num + 32U;

	if (irq < 32U || irq > MAX_NUM_IRQVECTOR) {
		return (Std_ReturnType)E_NOT_OK;
	}

    g_irqvector[irq] = NULL_PTR;
    return (Std_ReturnType)E_OK;
}

/**
* @brief          gic_handle_irq.
* @details        Interrupt handler entry function.
*
* @param[in]
*
* @return                     Returns the result of free
*                             @p E_NOT_OK or @p E_OK.
* @retval E_NOT_OK            succeeded.
* @retval E_OK                failed.
*
* @api
*/
void gic_handle_irq(struct pt_regs *regs)
{
	struct gic_chip_data *gic;
	void  *cpu_base;
	uint32 irqstat = 0, irqnr = 0;
	uint8 CoreId;

	CoreId = (uint8)Mcal_GetCoreID();

	gic = &gic_data[CoreId];
	cpu_base = gic_data_cpu_base(gic);

	if (NULL_PTR == cpu_base || NULL_PTR == regs) {
		return;
	}

	/* [GIC interrupt controller]: read the GICC_IAR interrupt acknowledgement register and confirm the interrupt ID */
	irqstat = readl((uint32)cpu_base + GIC_CPU_INTACK);
	irqnr = irqstat & GICC_IAR_INT_ID_MASK;  //0x3ff

	/* SPI interrupt processing */
	if (irqnr >= 32U && irqnr < MAX_NUM_IRQVECTOR) {
		if(NULL_PTR != g_irqvector[irqnr]) {
			g_irqvector[irqnr]();
		}
	}

	/* [GIC interrupt controller]: writes the GICC_EOIR interrupt end register to notify the CPU that the interface has completed processing the specified interrupt */
	writel(irqnr, (uint32)cpu_base + GIC_CPU_EOI);

	return;
}

/**
* @brief          Irq_Enable.
* @details        Enable the specified interrupt.
*
* @param[in]     irq_num: interrupt number
*
* @return        NONE
*
* @api
*/
void Irq_Enable(uint32 irq_num)
{
	/* Write GICD_ISENABLERn corresponding to the IRQ bit=1, indicating that forwarding from the distributor to the CPU interface is allowed */
	struct gic_chip_data *gic = NULL_PTR;
	uint32 mask = 0;
	uint32 irq = irq_num + 32U;
	uint8 CoreId;

	if (irq < 32U || irq > MAX_NUM_IRQVECTOR) {
		return;
	}

	CoreId = (uint8)Mcal_GetCoreID();
	gic = &gic_data[CoreId];

	mask = (uint32)1U << (irq % 32U);
	writel(mask, (uint32)gic_data_dist_base(gic) + GIC_DIST_ENABLE_SET + (irq / 32U) * 4U);
}

/**
* @brief          Irq_Disable.
* @details        Disable the specified interrupt.
*
* @param[in]     irq_num: interrupt number
*
* @return        NONE
*
* @api
*/
void Irq_Disable(uint32 irq_num)
{
	struct gic_chip_data *gic = NULL_PTR;
	uint32 mask = 0;
	uint32 irq = irq_num + 32U;
	uint8 CoreId;

	if (irq < 32U || irq > MAX_NUM_IRQVECTOR) {
		return;
	}

	CoreId = (uint8)Mcal_GetCoreID();
	gic = &gic_data[CoreId];

	mask = (uint32)1U << (irq % 32U);
	writel(mask, (uint32)gic_data_dist_base(gic) + GIC_DIST_ENABLE_CLEAR + (irq / 32U) * 4U);
}

#define IRQ_STOP_SEC_CODE
#include "Irq_MemMap.h"


#ifdef __cplusplus
}
#endif
