/**
*   @file    Irq_Reg_Gic.h
*   @implements Irq_Reg_Gic.h_Artifact
*   @version 1.0.0
*
*   @brief   Irq register description file.
*   @details Irq driver header file, containing the API specification and other variables
*              and functions that are exported by the Irq driver.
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

#ifndef IRQ_REG_GIC_H
#define IRQ_REG_GIC_H

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Reg_eSys.h"


/*=================================================================================================
*                               DEFINES AND MACROS
=================================================================================================*/

#define CONFIG_GIC0_DIST_ADDR           (AXERA_GIC400_1_BASEADDR + 0x1000U)
#define CONFIG_GIC0_CPU_ADDR            (AXERA_GIC400_1_BASEADDR + 0x2000U)
#define CONFIG_GIC1_DIST_ADDR           (AXERA_GIC400_2_BASEADDR + 0x1000U)
#define CONFIG_GIC1_CPU_ADDR            (AXERA_GIC400_2_BASEADDR + 0x2000U)

#define GIC_CPU_CTRL					0x00U
#define GIC_CPU_PRIMASK					0x04U
#define GIC_CPU_BINPOINT				0x08U
#define GIC_CPU_INTACK					0x0cU
#define GIC_CPU_EOI						0x10U
#define GIC_CPU_RUNNINGPRI				0x14U
#define GIC_CPU_HIGHPRI					0x18U
#define GIC_CPU_ALIAS_BINPOINT			0x1cU
#define GIC_CPU_ACTIVEPRIO				0xd0U
#define GIC_CPU_IDENT					0xfcU
#define GIC_CPU_DEACTIVATE				0x1000U

#define GICC_ENABLE						0x1U
#define GICC_INT_PRI_THRESHOLD			0xf0U

#define GIC_CPU_CTRL_EnableGrp0_SHIFT	0
#define GIC_CPU_CTRL_EnableGrp0			(1 << GIC_CPU_CTRL_EnableGrp0_SHIFT)
#define GIC_CPU_CTRL_EnableGrp1_SHIFT	1
#define GIC_CPU_CTRL_EnableGrp1			(1 << GIC_CPU_CTRL_EnableGrp1_SHIFT)
#define GIC_CPU_CTRL_AckCtl_SHIFT		2
#define GIC_CPU_CTRL_AckCtl				(1 << GIC_CPU_CTRL_AckCtl_SHIFT)
#define GIC_CPU_CTRL_FIQEn_SHIFT		3
#define GIC_CPU_CTRL_FIQEn				(1 << GIC_CPU_CTRL_FIQEn_SHIFT)
#define GIC_CPU_CTRL_CBPR_SHIFT			4
#define GIC_CPU_CTRL_CBPR				(1 << GIC_CPU_CTRL_CBPR_SHIFT)
#define GIC_CPU_CTRL_EOImodeNS_SHIFT	9
#define GIC_CPU_CTRL_EOImodeNS			(1 << GIC_CPU_CTRL_EOImodeNS_SHIFT)

#define GICC_IAR_INT_ID_MASK			0x3ffU
#define GICC_INT_SPURIOUS				1023U
#define GICC_DIS_BYPASS_MASK			0x1e0U

#define GIC_DIST_CTRL					0x000U
#define GIC_DIST_CTR					0x004U
#define GIC_DIST_IIDR					0x008U
#define GIC_DIST_IGROUP					0x080U
#define GIC_DIST_ENABLE_SET				0x100U
#define GIC_DIST_ENABLE_CLEAR			0x180U
#define GIC_DIST_PENDING_SET			0x200U
#define GIC_DIST_PENDING_CLEAR			0x280U
#define GIC_DIST_ACTIVE_SET				0x300U
#define GIC_DIST_ACTIVE_CLEAR			0x380U
#define GIC_DIST_PRI					0x400U
#define GIC_DIST_TARGET					0x800U
#define GIC_DIST_CONFIG					0xc00U
#define GIC_DIST_SOFTINT				0xf00U
#define GIC_DIST_SGI_PENDING_CLEAR		0xf10U
#define GIC_DIST_SGI_PENDING_SET		0xf20U

#define GICD_ENABLE						0x1U
#define GICD_DISABLE					0x0U
#define GICD_INT_ACTLOW_LVLTRIG			0x0U
#define GICD_INT_EN_CLR_X32				0xffffffffU
#define GICD_INT_EN_SET_SGI				0x0000ffffU
#define GICD_INT_EN_CLR_PPI				0xffff0000U
#define GICD_INT_DEF_PRI				(uint32)(0xa0U)
#define GICD_INT_DEF_PRI_X4				((GICD_INT_DEF_PRI << 24) | (GICD_INT_DEF_PRI << 16) | (GICD_INT_DEF_PRI << 8) | GICD_INT_DEF_PRI)

#define GICD_IIDR_IMPLEMENTER_SHIFT		0
#define GICD_IIDR_IMPLEMENTER_MASK		(0xfff << GICD_IIDR_IMPLEMENTER_SHIFT)
#define GICD_IIDR_REVISION_SHIFT		12
#define GICD_IIDR_REVISION_MASK			(0xf << GICD_IIDR_REVISION_SHIFT)
#define GICD_IIDR_VARIANT_SHIFT			16
#define GICD_IIDR_VARIANT_MASK			(0xf << GICD_IIDR_VARIANT_SHIFT)
#define GICD_IIDR_PRODUCT_ID_SHIFT		24
#define GICD_IIDR_PRODUCT_ID_MASK		(0xff << GICD_IIDR_PRODUCT_ID_SHIFT)


#define GICH_HCR						0x0U
#define GICH_VTR						0x4U
#define GICH_VMCR						0x8U
#define GICH_MISR						0x10U
#define GICH_EISR0 						0x20U
#define GICH_EISR1 						0x24U
#define GICH_ELRSR0 					0x30U
#define GICH_ELRSR1 					0x34U
#define GICH_APR						0xf0U
#define GICH_LR0						0x100U

#define GICH_HCR_EN						(1 << 0)
#define GICH_HCR_UIE					(1 << 1)
#define GICH_HCR_NPIE					(1 << 3)

#define GICH_LR_VIRTUALID				(0x3ff << 0)
#define GICH_LR_PHYSID_CPUID_SHIFT		(10)
#define GICH_LR_PHYSID_CPUID			(0x3ff << GICH_LR_PHYSID_CPUID_SHIFT)
#define GICH_LR_PRIORITY_SHIFT			23
#define GICH_LR_STATE					(3 << 28)
#define GICH_LR_PENDING_BIT				(1 << 28)
#define GICH_LR_ACTIVE_BIT				(1 << 29)
#define GICH_LR_EOI						(1 << 19)
#define GICH_LR_GROUP1					(1 << 30)
#define GICH_LR_HW						(1 << 31)

#define GICH_VMCR_ENABLE_GRP0_SHIFT		0
#define GICH_VMCR_ENABLE_GRP0_MASK		(1 << GICH_VMCR_ENABLE_GRP0_SHIFT)
#define GICH_VMCR_ENABLE_GRP1_SHIFT		1
#define GICH_VMCR_ENABLE_GRP1_MASK		(1 << GICH_VMCR_ENABLE_GRP1_SHIFT)
#define GICH_VMCR_ACK_CTL_SHIFT			2
#define GICH_VMCR_ACK_CTL_MASK			(1 << GICH_VMCR_ACK_CTL_SHIFT)
#define GICH_VMCR_FIQ_EN_SHIFT			3
#define GICH_VMCR_FIQ_EN_MASK			(1 << GICH_VMCR_FIQ_EN_SHIFT)
#define GICH_VMCR_CBPR_SHIFT			4
#define GICH_VMCR_CBPR_MASK				(1 << GICH_VMCR_CBPR_SHIFT)
#define GICH_VMCR_EOI_MODE_SHIFT		9
#define GICH_VMCR_EOI_MODE_MASK			(1 << GICH_VMCR_EOI_MODE_SHIFT)

#define GICH_VMCR_PRIMASK_SHIFT			27
#define GICH_VMCR_PRIMASK_MASK			(0x1f << GICH_VMCR_PRIMASK_SHIFT)
#define GICH_VMCR_BINPOINT_SHIFT		21
#define GICH_VMCR_BINPOINT_MASK			(0x7 << GICH_VMCR_BINPOINT_SHIFT)
#define GICH_VMCR_ALIAS_BINPOINT_SHIFT	18
#define GICH_VMCR_ALIAS_BINPOINT_MASK	(0x7 << GICH_VMCR_ALIAS_BINPOINT_SHIFT)

#define GICH_MISR_EOI					(1 << 0)
#define GICH_MISR_U						(1 << 1)

#define GICV_PMR_PRIORITY_SHIFT			3
#define GICV_PMR_PRIORITY_MASK			(0x1f << GICV_PMR_PRIORITY_SHIFT)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/



#ifdef __cplusplus
}
#endif

#endif
