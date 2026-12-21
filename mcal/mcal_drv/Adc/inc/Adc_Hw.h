//PRQA S 0602, 0603 EOF

#ifndef ADC_HW_H_
#define ADC_HW_H_

#include "Reg_eSys.h"

#ifdef __cplusplus
extern "C"
{
#endif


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

/****************************************************************************************************
* Register Definitions
****************************************************************************************************/

/** ADC - Register Layout Typedef */
typedef struct {
	__IO uint32 MANUAL_TEM_EN;                            /**< offset: 0x0 */
	__IO uint32 MANUAL_ADC_EN;                            /**< offset: 0x4 */
	__IO uint32 MANUAL_TEM_CRTL;                          /**< offset: 0x8 */
	__IO uint32 MANUAL_ADC_CRTL;                          /**< offset: 0xc */
	__IO uint32 CRTL;                                     /**< offset: 0x10 */
	__IO uint32 DIV_CLK_EN ;                              /**< offset: 0x14 */
	__IO uint32 ADC_DIV_CLK;                              /**< offset: 0x18 */
	__IO uint32 ADC_RSTN ;                                /**< offset: 0x1c */
	__IO uint32 FILTER ;                                  /**< offset: 0x20 */
	__IO uint32 FILTER_VOL_TRIGGER_EN;                    /**< offset: 0x24 */
	__IO uint32 STAP_TEMP;                                /**< offset: 0x28 */
	__IO uint32 MSR_ONE_EN;                               /**< offset: 0x2c */
	__I uint32 MSR_STATE;                                 /**< offset: 0x30 */
	__I uint32 EOC_CNT_TEMP0;                             /**< offset: 0x34 */
	__I uint32 EOC_CNT_TEMP1;                             /**< offset: 0x38 */
	__I uint32 EOC_CNT_TEMP2;                             /**< offset: 0x3c */
	__I uint32 EOC_CNT_TEMP3;                             /**< offset: 0x40 */
	__I uint32 EOC_CNT_AIN0;                              /**< offset: 0x44 */
	__I uint32 EOC_CNT_AIN1;                              /**< offset: 0x48 */
	__I uint32 EOC_CNT_AIN2;                              /**< offset: 0x4c */
	__I uint32 EOC_CNT_AIN3;                              /**< offset: 0x50 */
	__I uint32 EOC_CNT_AIN4;                              /**< offset: 0x54 */
	__I uint32 EOC_CNT_AIN5;                              /**< offset: 0x58 */
	__I uint32 EOC_CNT_AIN6;                              /**< offset: 0x5c */
	__I uint32 EOC_CNT_AIN7;                              /**< offset: 0x60 */
	__I uint32 EOC_CNT_AIN8;                              /**< offset: 0x64 */
	__I uint32 EOC_CNT_AIN9;                              /**< offset: 0x68 */
	__I uint32 EOC_CNT_AIN10;                             /**< offset: 0x6c */
	__I uint32 EOC_CNT_AIN11;                             /**< offset: 0x70 */
	__I uint32 EOC_CNT_AIN12;                             /**< offset: 0x74 */
	__I uint32 EOC_CNT_AIN13;                             /**< offset: 0x78 */
	__I uint32 EOC_CNT_AIN14;                             /**< offset: 0x7c */
	__I uint32 EOC_CNT_AIN15;                             /**< offset: 0x80 */
	__I uint32 EOC_CNT_AIN16;                             /**< offset: 0x84 */
	__I uint32 EOC_CNT_AIN17;                             /**< offset: 0x88 */
	__I uint32 EOC_CNT_AIN18;                             /**< offset: 0x8c */
	__I uint32 EOC_CNT_AIN19;                             /**< offset: 0x90 */
	__I uint32 MSR_RSLT_TEMP0;                            /**< offset: 0x94 */
	__I uint32 MSR_RSLT_TEMP1;                            /**< offset: 0x98 */
	__I uint32 MSR_RSLT_TEMP2;                            /**< offset: 0x9c */
	__I uint32 MSR_RSLT_TEMP3;                            /**< offset: 0xA0 */
	__I uint32 MSR_RSLT_AIN0;                             /**< offset: 0xA4 */
	__I uint32 MSR_RSLT_AIN1;                             /**< offset: 0xA8 */
	__I uint32 MSR_RSLT_AIN2;                             /**< offset: 0xAC */
	__I uint32 MSR_RSLT_AIN3;                             /**< offset: 0xB0 */
	__I uint32 MSR_RSLT_AIN4;                             /**< offset: 0xB4 */
	__I uint32 MSR_RSLT_AIN5;                             /**< offset: 0xB8 */
	__I uint32 MSR_RSLT_AIN6;                             /**< offset: 0xBC */
	__I uint32 MSR_RSLT_AIN7;                             /**< offset: 0xC0 */
	__I uint32 MSR_RSLT_AIN8;                             /**< offset: 0xC4 */
	__I uint32 MSR_RSLT_AIN9;                             /**< offset: 0xC8 */
	__I uint32 MSR_RSLT_AIN10;                            /**< offset: 0xCC */
	__I uint32 MSR_RSLT_AIN11;                            /**< offset: 0xD0 */
	__I uint32 MSR_RSLT_AIN12;                            /**< offset: 0xD4 */
	__I uint32 MSR_RSLT_AIN13;                            /**< offset: 0xD8 */
	__I uint32 MSR_RSLT_AIN14;                            /**< offset: 0xDC */
	__I uint32 MSR_RSLT_AIN15;                            /**< offset: 0xE0 */
	__I uint32 MSR_RSLT_AIN16;                            /**< offset: 0xE4 */
	__I uint32 MSR_RSLT_AIN17;                            /**< offset: 0xE8 */
	__I uint32 MSR_RSLT_AIN18;                            /**< offset: 0xEC */
	__I uint32 MSR_RSLT_AIN19;                            /**< offset: 0xF0 */
	__I uint32 MSR_RSLT_VREF;                             /**< offset: 0xF4 */
	__I uint32 MSR_FILTER_RSLT_AIN0;                      /**< offset: 0xF8 */
	__I uint32 MSR_FILTER_RSLT_AIN1;                      /**< offset: 0xFC */
	__I uint32 MSR_FILTER_RSLT_AIN2;                      /**< offset: 0x100 */
	__I uint32 MSR_FILTER_RSLT_AIN3;                      /**< offset: 0x104 */
	__I uint32 MSR_FILTER_RSLT_AIN4;                      /**< offset: 0x108 */
	__I uint32 MSR_FILTER_RSLT_AIN5;                      /**< offset: 0x10C */
	__I uint32 MSR_FILTER_RSLT_AIN6;                      /**< offset: 0x110 */
	__I uint32 MSR_FILTER_RSLT_AIN7;                      /**< offset: 0x114 */
	__I uint32 MSR_FILTER_RSLT_AIN8;                      /**< offset: 0x118 */
	__I uint32 MSR_FILTER_RSLT_AIN9;                      /**< offset: 0x11C */
	__I uint32 MSR_FILTER_RSLT_AIN10;                     /**< offset: 0x120 */
	__I uint32 MSR_FILTER_RSLT_AIN11;                     /**< offset: 0x124 */
	__I uint32 MSR_FILTER_RSLT_AIN12;                     /**< offset: 0x128 */
	__I uint32 MSR_FILTER_RSLT_AIN13;                     /**< offset: 0x12C */
	__I uint32 MSR_FILTER_RSLT_AIN14;                     /**< offset: 0x130 */
	__I uint32 MSR_FILTER_RSLT_AIN15;                     /**< offset: 0x134 */
	__I uint32 MSR_FILTER_RSLT_AIN16;                     /**< offset: 0x138 */
	__I uint32 MSR_FILTER_RSLT_AIN17;                     /**< offset: 0x13C */
	__I uint32 MSR_FILTER_RSLT_AIN18;                     /**< offset: 0x140 */
	__I uint32 MSR_FILTER_RSLT_AIN19;                     /**< offset: 0x144 */
	__IO uint32 MON_CHANNEL;                              /**< offset: 0x148 */
	__IO uint32 MON_EN;                                   /**< offset: 0x14C */
	__IO uint32 MON_INTERVAL;                             /**< offset: 0x150 */
	__IO uint32 TEMP_HIGH;                                /**< offset: 0x154 */
	__IO uint32 TEMP_MEDIAN;                              /**< offset: 0x158 */
	__IO uint32 TEMP_LOW;                                 /**< offset: 0x15C */
	__IO uint32 AIN0_THR_LOW;                             /**< offset: 0x160 */
	__IO uint32 AIN0_THR_HIGH;                            /**< offset: 0x164 */
	__IO uint32 AIN1_THR_LOW;                             /**< offset: 0x168 */
	__IO uint32 AIN1_THR_HIGH;                            /**< offset: 0x16C */
	__IO uint32 AIN2_THR_LOW;                             /**< offset: 0x170 */
	__IO uint32 AIN2_THR_HIGH;                            /**< offset: 0x174 */
	__IO uint32 AIN3_THR_LOW;                             /**< offset: 0x178 */
	__IO uint32 AIN3_THR_HIGH;                            /**< offset: 0x17C */
	__IO uint32 AIN4_THR_LOW;                             /**< offset: 0x180 */
	__IO uint32 AIN4_THR_HIGH;                            /**< offset: 0x184 */
	__IO uint32 AIN5_THR_LOW;                             /**< offset: 0x188 */
	__IO uint32 AIN5_THR_HIGH;                            /**< offset: 0x18C */
	__IO uint32 AIN6_THR_LOW;                             /**< offset: 0x190 */
	__IO uint32 AIN6_THR_HIGH;                            /**< offset: 0x194 */
	__IO uint32 AIN7_THR_LOW;                             /**< offset: 0x198 */
	__IO uint32 AIN7_THR_HIGH;                            /**< offset: 0x19C */
	__IO uint32 AIN8_THR_LOW;                             /**< offset: 0x1A0 */
	__IO uint32 AIN8_THR_HIGH;                            /**< offset: 0x1A4 */
	__IO uint32 AIN9_THR_LOW;                             /**< offset: 0x1A8 */
	__IO uint32 AIN9_THR_HIGH;                            /**< offset: 0x1AC */
	__IO uint32 AIN10_THR_LOW;                            /**< offset: 0x1B0 */
	__IO uint32 AIN10_THR_HIGH;                           /**< offset: 0x1B4 */
	__IO uint32 AIN11_THR_LOW;                            /**< offset: 0x1B8 */
	__IO uint32 AIN11_THR_HIGH;                           /**< offset: 0x1BC */
	__IO uint32 AIN12_THR_LOW;                            /**< offset: 0x1C0 */
	__IO uint32 AIN12_THR_HIGH;                           /**< offset: 0x1C4 */
	__IO uint32 AIN13_THR_LOW;                            /**< offset: 0x1C8 */
	__IO uint32 AIN13_THR_HIGH;                           /**< offset: 0x1CC */
	__IO uint32 AIN14_THR_LOW;                            /**< offset: 0x1D0 */
	__IO uint32 AIN14_THR_HIGH;                           /**< offset: 0x1D4 */
	__IO uint32 AIN15_THR_LOW;                            /**< offset: 0x1D8 */
	__IO uint32 AIN15_THR_HIGH;                           /**< offset: 0x1DC */
	__IO uint32 AIN16_THR_LOW;                            /**< offset: 0x1E0 */
	__IO uint32 AIN16_THR_HIGH;                           /**< offset: 0x1E4 */
	__IO uint32 AIN17_THR_LOW;                            /**< offset: 0x1E8 */
	__IO uint32 AIN17_THR_HIGH;                           /**< offset: 0x1EC */
	__IO uint32 AIN18_THR_LOW;                            /**< offset: 0x1F0 */
	__IO uint32 AIN18_THR_HIGH;                           /**< offset: 0x1F4 */
	__IO uint32 AIN19_THR_LOW;                            /**< offset: 0x1F8 */
	__IO uint32 AIN19_THR_HIGH;                           /**< offset: 0x1FC */
	__IO uint32 INTR_MASK_VOL_HIGH;                       /**< offset: 0x200 */
	__IO uint32 INTR_CLR_VOL_HIGH;                        /**< offset: 0x204 */
	__IO uint32 INTR_RAW_VOL_HIGH;                        /**< offset: 0x208 */
	__IO uint32 INTR_STS_VOL_HIGH;                        /**< offset: 0x20C */
	__IO uint32 INTR_MASK_VOL_LOW;                        /**< offset: 0x210 */
	__IO uint32 INTR_CLR_VOL_LOW;                         /**< offset: 0x214 */
	__IO uint32 INTR_RAW_VOL_LOW;                         /**< offset: 0x218 */
	__IO uint32 INTR_STS_VOL_LOW;                         /**< offset: 0x21C */
	__IO uint32 INTR_MASK_OTHER;                          /**< offset: 0x220 */
	__IO uint32 INTR_CLR_OTHER;                           /**< offset: 0x224 */
	__IO uint32 INTR_RAW_OTHER;                           /**< offset: 0x228 */
	__IO uint32 INTR_STS_OTHER;                           /**< offset: 0x22C */
	__IO uint32 HIGH_HEAT_EN_CLR;                         /**< offset: 0x230 */
	__IO uint32 HIGH_HEAT_EN_STS;                         /**< offset: 0x234 */
} ADC_Type, *ADC_MemMapPtr;

/* ADC - Peripheral instance base addresses */
/** Peripheral ADC_0 base address */
#define IP_ADC_0_BASE                           AXERA_THM_CTRL_BASEADDR
/** Peripheral ADC_0 base pointer */
#define IP_ADC_0                                ((ADC_Type *)IP_ADC_0_BASE)
/** Array initializer of ADC peripheral base addresses */
#define IP_ADC_BASE_ADDRS                       { IP_ADC_0_BASE }
/** Array initializer of ADC peripheral base pointers */
#define IP_ADC_BASE_PTRS                        { IP_ADC_0 }

/*!
 * @addtogroup ADC_Register_Masks ADC Register Masks
 * @{
 */
#define ADC_DEFAULT_MASK              (0xFFFFFFFFU)
#define ADC_REG_OFFSET                (0x4U)

#define ADC_DIV_CLK_EN_MASK           (0x1U)
#define THM_DIV_CLK_EN_MASK           (0x2U)
#define ADC_RST_EN_MASK               (0x1U)
#define FILTER_VOL_TRIGGER_EN_MASK    (0x1U)
#define THM_VREF_SHIFT                (5U)
#define THM_VREF_VAL(x)               ((uint32)(((uint32)(x)) << THM_VREF_SHIFT))
#define MSR_ONE_VREF_SHIFT            (4U)
#define MSR_ONE_VREF_EN               ((uint32)(((uint32)(1)) << MSR_ONE_VREF_SHIFT))
#define MON_CHANNEL_MASK(x)           ((uint32)(((uint32)(1)) << (x)))
#define MON_EN_MASK                   (0x1U)
#define MSR_RSLT_VAL_OFFSET           (0x94U)
#define MSR_RSLT_VREF_VAL             (0xF4U)
#define MSR_RSLT_FILTER_VAL_OFFSET    (0xF8U)
#define AX_ADC_CALCULATE_TIMEOUT      (10000000)
#define MSR_RSLT_FILTER_RSLT_AIN17    (0x13CU)
#define MSR_RSLT_FILTER_RSLT_AIN19    (0x144U)
#define ADC_VPTATSEL_MASK             (0x1FU)
#define THM_VREF_MASK                 (0x7FU)
#define MSR_ONE_RAW_INT_STS           (0x100U)
#define MON_INTERVAL_MASK             (0x3CU)

#define AXERA_CRTL                    (IP_ADC_0_BASE + 0x10U)
#define AXERA_DIV_CLK_EN              (IP_ADC_0_BASE + 0x14U)
#define AXERA_ADC_RSTN                (IP_ADC_0_BASE + 0x1cU)
#define AXERA_FILTER_VOL_TRIGGER_EN   (IP_ADC_0_BASE + 0x24U)
#define AXERA_STAP_TEMP               (IP_ADC_0_BASE + 0x28U)
#define AXERA_THM_MON_CH              (IP_ADC_0_BASE + 0x148U)
#define AXERA_THM_TEMP_HIGH           (IP_ADC_0_BASE + 0x154U)
#define AXERA_THM_TEMP_MEDIAN         (IP_ADC_0_BASE + 0x158U)
#define AXERA_THM_TEMP_LOW            (IP_ADC_0_BASE + 0x15CU)

#define ABORT_THM_EN                  BIT(12)
#define SAFETY_RST_CTRL_SET           (AXERA_GLB_AON_BASEADDR + 0x10U)
#define SAFETY_RST_CTRL_CLR           (AXERA_GLB_AON_BASEADDR + 0x14U)

#define VREF_RSLT_CHANNEL             (22U)

/****************************************************************************************************
* Field Definition Macros
****************************************************************************************************/
void adc_inter_reg_write(uint32 set_addr, uint32 set_val);

#ifdef __cplusplus
}
#endif
#endif  /* HW_ADC_H_ */
