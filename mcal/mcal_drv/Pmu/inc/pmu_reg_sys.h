/*!
 * @file pmu_reg_sys.h
 * @version 1.0
 * @date 2024-06-12
 * @brief Peripheral Access Layer for M57_PMU
 *
 * This file contains register definitions and macros for easy access to their
 * bit fields.
 *
 * This file assumes LITTLE endian system.
 */

/* Prevention from multiple including the same memory map */
#if !defined(PMU_REG_SYS_H_)  /* Check if memory map has not been already included */
#define PMU_REG_SYS_H_

#include "Reg_eSys_Common.h"
#include "Reg_eSys_Mcu.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"
#include "Pmu_Cfg.h"

/* IO definitions (access restrictions to peripheral registers) */
/**
*   IO Type Qualifiers are used
*   \li to specify the access to peripheral variables.
*   \li for automatic generation of peripheral register debug information.
*/
#ifndef __IO
#ifdef __cplusplus
  #define   __I     volatile             /*!< Defines 'read only' permissions                 */
#else
  #define   __I     volatile const       /*!< Defines 'read only' permissions                 */
#endif
#define     __O     volatile             /*!< Defines 'write only' permissions                */
#define     __IO    volatile             /*!< Defines 'read / write' permissions              */
#endif

/** PMU - Register Layout Typedef */
typedef struct {
	__IO uint32 SLEEP_EN;                           /**< offset: 0x0 */
	__IO uint32 WAKEUP;                             /**< offset: 0x4 */
	__IO uint32 PWR_STATE;                          /**< offset: 0x8 */
	__IO uint32 PWR_WAIT0;                          /**< offset: 0xc */
	__IO uint32 PWR_WAIT1;                          /**< offset: 0x10 */
	__IO uint32 POWEROFF_BYPASS ;                   /**< offset: 0x14 */
	__IO uint32 DPHY_PWR_CTRL;                      /**< offset: 0x18 */
	__IO uint32 SLP_FRC_EN ;                        /**< offset: 0x1c */
	__IO uint32 SLP_FRC_SW ;                        /**< offset: 0x20 */
	__IO uint32 CLK_FRC_EN;                         /**< offset: 0x24 */
	__IO uint32 CLK_FRC_SW;                         /**< offset: 0x28 */
	__IO uint32 RST_FRC_EN;                         /**< offset: 0x2c */
	__IO uint32 RST_FRC_SW;                         /**< offset: 0x30 */
	__IO uint32 SLP_BYPASS;                         /**< offset: 0x34 */
	__IO uint32 DEEP_SLEEP_CTRL;                    /**< offset: 0x38 */
	__I uint32 PD_STATUS;                           /**< offset: 0x3c */
} PMU_Type, *PMU_MemMapPtr;

/**
@brief  MAIN PMU
@details M57 System Memory Map
*/
#define AXERA_MAIN_PMU_BASEADDR                 ((uint32)0x6080000UL)

/* PMU - Peripheral instance base addresses */
/** MAIN PMU base address */
#define IP_MAIN_PMU_BASE                         AXERA_MAIN_PMU_BASEADDR

/** MAIN PMU base pointer */
#define IP_MAIN_PMU                              ((ADC_Type *)IP_MAIN_PMU_BASE)
/** Array initializer of MAIN PMU base addresses */
#define IP_ADC_BASE_ADDRS                       { IP_MAIN_PMU_BASE }
/** Array initializer of MAIN PMUbase pointers */
#define IP_ADC_BASE_PTRS                        { IP_MAIN_PMU }

/**
@brief  MAIN PWR DOWN RDY on GLB_AON
*/
#define AXERA_MAIN_PWR_DOWN_RDY               (AXERA_GLB_AON_BASEADDR + 0x70UL)
#define AXERA_MAIN_PWR_DOWN_RDY_BIT           (2U)
#define AXERA_MAIN_PWR_DOWN_RDY_MASK          (0x4U)
#define AXERA_MAIN_PWR_DOWN_RDY_VAL           (1)

//A55 CPU SYS
#define CPU_SYS_GLB_BASE                    (0x8010000UL)
#define CPU_SYS_OFF_STATE_ADDR				(CPU_SYS_GLB_BASE + 0xCCUL)
#define CPU_SYS_PCHN_CTRL_CORE0_SET_ADDR	(CPU_SYS_GLB_BASE + 0x430UL)
#define CPU_SYS_INT_DIS_CLR_ADDR			(CPU_SYS_GLB_BASE + 0x868UL)
#define CPU_SYS_SLP_CTRL_CLR_ADDR			(CPU_SYS_GLB_BASE + 0x86CUL)
#define CPU_SYS_LPC_CFG1_CLR_ADDR			(CPU_SYS_GLB_BASE + 0x8D4UL)
#define BIT_CPU_SYS_CFG_SLP_EN_CLR			0x100U
#define BIT_CPU_SYS_CFG_DATA_IDLE_EN_CLR	0x2U
#define BIT_CPU_SYS_LPC_DATA_IDLE_EN_CLR	0x20U
#define BIT_CPU_SYS_LPC_CFG_BUS_IDLE_EN_CLR	0x200U
#define BIT_CPU_SYS_CFG_INT_DIS_EN_CLR		0xFU
#define CPU_CORE_SLEEP_REQ_STATE			0x1EU

//COMMON SYS PMU
#define COMMON_SYS_PMU_GLB_BASE             (0x6080000UL)
#define COMMON_SYS_PMU_PWR_STATE_ADDR		(COMMON_SYS_PMU_GLB_BASE + 0x08UL)
#define BIT_CPU_SYS_PWR_STATE_MASK			0xFU
#define COMMON_SYS_PMU_SLP_EN_SET_ADDR		(COMMON_SYS_PMU_GLB_BASE + 0x64UL)
#define COMMON_SYS_PMU_SLP_EN_CLR_ADDR		(COMMON_SYS_PMU_GLB_BASE + 0x68UL)
#define COMMON_SYS_PMU_WAKEUP_EN_SET_ADDR	(COMMON_SYS_PMU_GLB_BASE + 0x6CUL)
#define COMMON_SYS_PMU_WAKEUP_EN_CLR_ADDR	(COMMON_SYS_PMU_GLB_BASE + 0x70UL)
#define COMMON_SYS_PMU_SLP_FRC_EN_SET_ADDR	(COMMON_SYS_PMU_GLB_BASE + 0x94UL)
#define COMMON_SYS_PMU_SLP_FRC_EN_CLR_ADDR	(COMMON_SYS_PMU_GLB_BASE + 0x98UL)
#define COMMON_SYS_PMU_SLP_FRC_SW_SET_ADDR	(COMMON_SYS_PMU_GLB_BASE + 0x9CUL)
#define COMMON_SYS_PMU_SLP_FRC_SW_CLR_ADDR	(COMMON_SYS_PMU_GLB_BASE + 0xA0UL)
#define BIT_PMU_SYS_CPU_SLP_EN_CLR			BIT(0)
#define BIT_PMU_SYS_CPU_WAKEUP_EN_SET		BIT(0)
#define BIT_PMU_SYS_CPU_WAKEUP_EN_CLR		BIT(0)

//SAFETY SYS PMU
#define SAFETY_SYS_PMU_MCU_SYS_SLP_REQ_SET_ADDR	(AXERA_PMU_BASEADDR + 0xBCUL)
#define SAFETY_SYS_PMU_MCU_SYS_SLP_REQ_CLR_ADDR	(AXERA_PMU_BASEADDR + 0xC0UL)
#define BIT_PMU_SYS_MCU_SYS_SLP_REQ_EN_SET		BIT(0)
#define SAFETY_SYS_PMU_SLP_EN_SET_ADDR			(AXERA_PMU_BASEADDR + 0x6CUL)
#define SAFETY_SYS_PMU_SLP_EN_CLR_ADDR			(AXERA_PMU_BASEADDR + 0x70UL)
#define BIT_PMU_SYS_CLP_EN_SET					BIT(0)
#define SAFETY_SYS_PMU_SLEEP_CTRL_SET_ADDR		(AXERA_PMU_BASEADDR + 0xCCUL)
#define BIT_PMU_SYS_XTAL_SLP_BYPASS_EN_SET		BIT(0)
#define SAFETY_SYS_PMU_SLEEP_EIC_ADDR			(AXERA_PMU_BASEADDR + 0x38UL)
#define BIT_PMU_SYS_TIMER_INT_EN_SET			BIT(0)
#define BIT_PMU_SYS_WDT_INT_EN_SET				BIT(1)
#define BIT_PMU_SYS_DEB_GPIO_EN_SET				BIT(3)
#define BIT_PMU_SYS_CAN_EN_SET					BIT(5)
#define SAFETY_SYS_PMU_MCU_WAKEUP_CPU_SET_ADDR	(AXERA_PMU_BASEADDR + 0xE4UL)
#define SAFETY_SYS_PMU_MCU_WAKEUP_CPU_CLR_ADDR	(AXERA_PMU_BASEADDR + 0xE8UL)
#define BIT_PMU_SYS_WAKEUP_CPU_EN_SET			BIT(0)
#define BIT_PMU_SYS_WAKEUP_CPU_EN_CLR			BIT(0)
#define SAFETY_SYS_PMU_INT_MASK_PWRON_SET_ADDR	(AXERA_PMU_BASEADDR + 0xECUL)
#define SAFETY_SYS_PMU_INT_CLR_PWRON_SET_ADDR	(AXERA_PMU_BASEADDR + 0xF4UL)
#define SAFETY_SYS_PMU_INT_MASK_PWROFF_SET_ADDR	(AXERA_PMU_BASEADDR + 0xF8UL)
#define SAFETY_SYS_PMU_INT_CLR_PWROFF_SET_ADDR	(AXERA_PMU_BASEADDR + 0x100UL)
#define BIT_PMU_SYS_INT_MASK_EN_SET				BIT(0)
#define BIT_PMU_SYS_INT_CLR_SET					BIT(0)

//COMMON SYS GLB
#define COMMON_SYS_GLB_BASE             (0x6100000UL)
#define COMMON_SYS_GLB_DUMMY_SW2	(COMMON_SYS_GLB_BASE + 0xDCUL)

//SAFETY SYS GLB
#define SAFETY_SYS_GLB_BASE						(AXERA_SAFETY_SYS_GLB_BASEADDR)
#define SAFETY_SYS_GLB_LPC_CFG_F0_SET_ADDR		(SAFETY_SYS_GLB_BASE + 0xCCUL)
#define SAFETY_SYS_GLB_LPC_CFG_F0_CLR_ADDR		(SAFETY_SYS_GLB_BASE + 0xD0UL)
#define BIT_SAFETY_LPC_CFG_BUS_IDLE_EN_SET		BIT(3)
#define BIT_SAFETY_LPC_DATA_BUS_IDLE_EN_SET		BIT(15)
#define BIT_SAFETY_LPC_DATA_IDLE_EN_SET			BIT(16)
#define SAFETY_SYS_GLB_LPC_CFG_F1_SET_ADDR		(SAFETY_SYS_GLB_BASE + 0xD8UL)
#define SAFETY_SYS_GLB_LPC_CFG_F1_CLR_ADDR		(SAFETY_SYS_GLB_BASE + 0xDCUL)
#define BIT_SAFETY_LPC_SLP_EN_SET				BIT(17)
#define SAFETY_SYS_GLB_SPL_CTRL_ADDR			(SAFETY_SYS_GLB_BASE + 0x210UL)
#define SAFETY_SYS_GLB_SPL_CTRL_SET_ADDR		(SAFETY_SYS_GLB_BASE + 0x214UL)
#define SAFETY_SYS_GLB_SPL_CTRL_CLR_ADDR		(SAFETY_SYS_GLB_BASE + 0x218UL)
#define BIT_SAFETY_GIC400_DISABLE_SET			BIT(0)
#define BIT_SAFETY_GIC400_DISABLE_CLR			BIT(0)

//SAFETY SYS GLB AON
#define SAFETY_SYS_GLB_AON_BASE					(AXERA_GLB_AON_BASEADDR)
#define SAFETY_SYS_R5F_RST_CTRL_CLR_ADDR		(SAFETY_SYS_GLB_AON_BASE + 0x14UL)
#define BIT_SAFETY_ABORT_WDT4_CLR				BIT(10)
#define MAIN_READY_ADDR							(AXERA_GLB_AON_BASEADDR + 0x1CUL)
#define SAFETY_SYS_R5F_F1_ADDR					(SAFETY_SYS_GLB_AON_BASE + 0x44UL)
#define BIT_SAFETY_CORE1_NWFI_STOPEPED			BIT(25)
#define BIT_SAFETY_CORE1_CLK_STOPEPED			BIT(21)
#define SAFETY_SYS_DEB_GPIO_INT_TYPE_SET_ADDR	(SAFETY_SYS_GLB_AON_BASE + 0x80UL)
#define SAFETY_SYS_DEB_WAKEUP_INT_TYPE_WEIGH	0x3U
#define SAFETY_SYS_DEB_WAKEUP_NUM				0x8U
#define SAFETY_SYS_DEB_WAKEUP_INT_TYPE_HIGH		0x6DB6DB
#define SAFETY_SYS_DEB_GPIO_INT_CFG_MASK_ADDR	(SAFETY_SYS_GLB_AON_BASE + 0x8CUL)
#define SAFETY_SYS_DEB_WAKEUP_INT_MASK_EN		0xFF00
#define SAFETY_SYS_DEB_WAKEUP_INT_CLR_EN		0xFFU
#define SAFETY_SYS_DEB_GPIO_INT_CFG_CLR_ADDR	(SAFETY_SYS_GLB_AON_BASE + 0x90UL)
#define SAFETY_SYS_BOND_OPT0					(SAFETY_SYS_GLB_AON_BASE + 0xD0UL)
#define OPT0_SPLIT_MODE_MASK					BIT(16)

#define SAFETY_SYS_POWER_SET_ADDR				(SAFETY_SYS_GLB_AON_BASE + 0x2CUL)
#define SAFETY_SYS_POWER_SET_SET_ADDR			(SAFETY_SYS_GLB_AON_BASE + 0x30UL)
#define SAFETY_SYS_POWER_SET_CLR_ADDR			(SAFETY_SYS_GLB_AON_BASE + 0x34UL)
#define SWCTRL_MAIN_PERON_SET					BIT(0)

#define SAFETY_SW_DIS_MAIN_SET_SET_ADDR			(SAFETY_SYS_GLB_AON_BASE + 0x15CUL)
#define SAFETY_SW_DIS_MAIN_SET_CLR_ADDR			(SAFETY_SYS_GLB_AON_BASE + 0x160UL)
#define SW_DISCONN_MAIN_BUS_SET					BIT(0)

//SAFETY SYS WRAP CLK
#define SAFETY_SYS_WRAP_CLK_BASE			(AXERA_WRAP_CK_RST_BASEADDR)
#define SAFETY_SYS_WRAP_CLK_M_EB0_SET_ADDR	(SAFETY_SYS_WRAP_CLK_BASE + 0x420UL)
#define SAFETY_SYS_WRAP_CLK_M_EB0_CLR_ADDR	(SAFETY_SYS_WRAP_CLK_BASE + 0x820UL)
#define BIT_SAFETY_SYS_RGMII_TX_EB_CLR		BIT(6)
#define BIT_SAFETY_SYS_RMII_PHY_EB_CLR		BIT(7)
#define BIT_SAFETY_SYS_EPHY_REF_EB_CLR		BIT(9)
#define BIT_SAFETY_SYS_EMAC_PTP_EB_CLR		BIT(10)
#define SAFETY_SYS_WRAP_CLK_G_EB0_SET_ADDR	(SAFETY_SYS_WRAP_CLK_BASE + 0x440UL)
#define SAFETY_SYS_WRAP_CLK_G_EB0_CLR_ADDR	(SAFETY_SYS_WRAP_CLK_BASE + 0x840UL)
#define BIT_SAFETY_SYS_EMAC_EB_CLR			BIT(3)
#define BIT_SAFETY_SYS_PCLK_GZIP_EB_CLR		BIT(25)
#define BIT_SAFETY_SYS_ACLK_GZIP_EB_CLR		BIT(26)
#define BIT_SAFETY_SYS_PCLK_CRC_EB_CLR		BIT(30)
#define BIT_SAFETY_SYS_CLK_CRC_EB_CLR		BIT(31)
#define SAFETY_SYS_WRAP_CLK_G_EB1_SET_ADDR	(SAFETY_SYS_WRAP_CLK_BASE + 0x444UL)
#define SAFETY_SYS_WRAP_CLK_G_EB1_CLR_ADDR	(SAFETY_SYS_WRAP_CLK_BASE + 0x844UL)
#define BIT_SAFETY_SYS_PCLK_DMA_PER_EB_CLR	BIT(0)
#define BIT_SAFETY_SYS_CLK_DMA_PER_EB_CLR	BIT(1)
#define BIT_SAFETY_SYS_PCLK_DMA_EB_CLR		BIT(2)
#define BIT_SAFETY_SYS_CLK_DMA_EB_CLR		BIT(3)
#define SAFETY_SYS_WRAP_CLK_G_EB3_SET_ADDR		(SAFETY_SYS_WRAP_CLK_BASE + 0x44CUL)
#define SAFETY_SYS_WRAP_CLK_G_EB3_CLR_ADDR		(SAFETY_SYS_WRAP_CLK_BASE + 0x84CUL)
#define BIT_SAFETY_SYS_PCLK_CE_EB_CLR		BIT(9)
#define BIT_SAFETY_SYS_CLK_CE_CNT_EB_CLR	BIT(10)
#define BIT_SAFETY_SYS_CLK_CE_EB_CLR		BIT(11)
#define SAFETY_SYS_WRAP_CLK_SW_RST2_CLR_ADDR	(SAFETY_SYS_WRAP_CLK_BASE + 0x928UL)
#define BIT_SAFETY_SYS_WRAP_CLK_LPC_SW_CLR		BIT(29)

//SAFETY SYS TOP CLK
#define SAFETY_SYS_TOP_CLK_BASE					(AXERA_TOP_CK_RST_BASEADDR)
#define SAFETY_SYS_TOP_CLK_G_EB0_SET_ADDR		(SAFETY_SYS_TOP_CLK_BASE + 0x440UL)
#define BIT_SAFETY_SYS_TOP_CLK_LPC_EB_EN		BIT(1)
#define SAFETY_SYS_TOP_CLK_SW_RST0_CLR_ADDR		(SAFETY_SYS_TOP_CLK_BASE + 0x920UL)
#define BIT_SAFETY_SYS_TOP_CLK_LPC_SW_RST_CLR	BIT(1)

//Mailbox
#define AXERA_MAILBOX_WAKEUP_CHANNEL			(25)
#define AXERA_MAILBOX_RCORE1_ADDR				(4)

/* Used for Axera PMU STL write-back read check error flag, allowing the R core to detect that an STL error has occurred */
#define AXERA_PMU_STL_ERR_MAGIC	0x55AA5A5AU

#define CHIP_SUSPEND_END_TIMER_BASE          (AXERA_FCU_BASEADDR + 0x24UL)
#define CHIP_RESUME_START_TIMER_BASE         (AXERA_FCU_BASEADDR + 0x30UL)

int Main_Pwr_Down_Ready_Read(void);
void Wakeup_Main_Cpu_Core_Reg_Set(void);
#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
void Main_Cpu_Force_Sleep_Clear(void);
#endif
void Pmu_Hw_Config(void);
void R5f_Start_Sleep_Set(void);
void Wakeup_Deb_Gpio_Init(Wakeup_Source_Cfg *Source_Cfg);

#endif  /* #if !defined(PMU_REG_SYS_H_) */
