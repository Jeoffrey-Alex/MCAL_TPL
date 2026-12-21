#ifndef __CONFIG_M57_COMMON_H
#define __CONFIG_M57_COMMON_H

#include "CompilerDefinition.h"
/************************* Common Config: boot **************************/

#define CONFIG_TCMA_CORE0_ADDR     0x0      //core0 view
#define CONFIG_TCMA_CORE1_ADDR     0x480000 //core0 view

#ifdef _ARM_DS6_C_M57_

#define __svc_stack_start Image$$SVC_STACK$$ZI$$Limit
#define  __irq_stack_start Image$$IRQ_STACK$$ZI$$Limit
#define  __user_stack_start Image$$USER_STACK$$ZI$$Limit
#define  __fiq_stack_start Image$$FIQ_STACK$$ZI$$Limit
#define  __abort_stack_start Image$$ABORT_STACK$$ZI$$Limit
#define  __undefined_stack_start Image$$UNDEFINED_STACK$$ZI$$Limit

#define __bss_start Image$$ERAM_BSS$$Base
#define __bss_end Image$$ERAM_BSS$$ZI$$Limit

#define __bss_ddr_start Image$$EDDR_BSS$$Base
#define __bss_ddr_end Image$$EDDR_BSS$$ZI$$Limit

#define __vectors_start .vectors$$Base
#define __vectors_end .vectors$$Limit

#define __tcmb_start 0x10000 //LR_TCMB$$Base
#define __tcmb_end  0x18000  //LR_TCMB$$Limit
#endif

/************************* Config: mpu/cache **************************/
#define ENABLE_GLOBAL_ICACHE               1
#define ENABLE_GLOBAL_DCACHE               0

#define ENABLE_CACHEABLE_FOR_SAFETY_OCM    1
#define ENABLE_CACHEABLE_FOR_SAFETY_IRAM   0
#define ENABLE_CACHEABLE_FOR_NPU_OCM       0
#define ENABLE_CACHEABLE_FOR_REMAP_DDR     1

#endif /* __CONFIG_M57_COMMON_H */
