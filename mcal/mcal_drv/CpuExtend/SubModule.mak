MCAL_DRV_CPU_EXTEND_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/CpuExtend

#CpuExtend
CPPFLAGS += -DSUPPORT_CDD_DRV_CPU_EXTEND
CPPFLAGS += -I $(MCAL_DRV_CPU_EXTEND_PATH)/inc

OBJS += $(MCAL_DRV_CPU_EXTEND_PATH)/src/CpuExtend.o


#CPU_STL
CONFIG_SAFETY_CPU_AXERA_STL = $(shell grep 'CONFIG_SAFETY_CPU_AXERA_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | cut -d' ' -f3)
ifeq ($(CONFIG_SAFETY_CPU_AXERA_STL), STD_ON)

#CPU GIC STL Files
OBJS += $(MCAL_DRV_CPU_EXTEND_PATH)/src/Gic_stl.o

#Config for CPU GORE STL
ifeq ($(MCU_COMPILER_CHOOSE), ARMCLANG)
VFP_PRESENT ?= TRUE
ifeq ($(strip $(VFP_PRESENT)), TRUE)
CPPFLAGS += -DVFP_PRESENT
else
CPPFLAGS += -mfpu=none
endif
endif

#CPU STL Files
OBJS += $(MCAL_DRV_CPU_EXTEND_PATH)/src/Cpu_stl.o
OBJS += $(MCAL_DRV_CPU_EXTEND_PATH)/src/Cpu_stl_asm.o

#CPU CORE STL Files From ARM
STL_HOME            = $(MCAL_DRV_CPU_EXTEND_PATH)/src/r5_stl

LIST_DIR            = $(STL_HOME)/cfg/list

SHARED              = $(STL_HOME)/shared
#shared_objs        := $(patsubst %.c, %.o, $(wildcard $(SHARED)/src/*.c))
#shared_asm_objs    += $(patsubst %.S, %.o, $(wildcard $(SHARED)/src/*.S))
shared_objs         := $(SHARED)/src/r5_stl_controller.o $(SHARED)/src/r5_stl_global_func.o
shared_asm_objs     += $(SHARED)/src/r5_stl_global_func_asm.o

SCHEDULER           = $(STL_HOME)/scheduler
#scheduler_src       = $(wildcard $(SCHEDULER)/src/*.c)
#scheduler_asm_src  += $(wildcard $(SCHEDULER)/src/*.S)
#scheduler_objs     := $(patsubst %.c, %.o, $(wildcard $(SCHEDULER)/src/*.c))
#scheduler_asm_objs += $(patsubst %.S, %.o, $(wildcard $(SCHEDULER)/src/*.S))
scheduler_objs      := $(SCHEDULER)/src/r5_stl.o $(SCHEDULER)/src/r5_stl_scheduler.o $(SCHEDULER)/src/r5_stl_scheduler_dfa.o
scheduler_asm_objs  += $(SCHEDULER)/src/r5_stl_scheduler_asm.o $(SCHEDULER)/src/r5_stl_scheduler_dfa_asm.o

STL_DPU             = $(STL_HOME)/stl_dpu
#stl_dpu_objs       := $(patsubst %.c, %.o, $(wildcard $(STL_DPU)/src/*.c))
#stl_dpu_asm_objs   += $(patsubst %.S, %.o, $(wildcard $(STL_DPU)/src/*.S))
stl_dpu_objs     := \
	$(STL_DPU)/src/r5_stl_dpu_mac_p002_n004.o \
	$(STL_DPU)/src/r5_stl_dpu_alu_p004_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_alu_p005_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_alu_p006_n002.o \
	$(STL_DPU)/src/r5_stl_dpu_cp15_p007_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_decarm_p009_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_decthumb_p010_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_cc_p011_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_dualissue_p012_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_ldrstr_p013_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_thumb_p014_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_cpsr_p015_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_common_func.o
ifeq ($(MCU_COMPILER_CHOOSE), ARMCLANG)
stl_dpu_objs += \
	$(STL_DPU)/src/r5_stl_dpu_div_p001_n002.o \
	$(STL_DPU)/src/r5_stl_dpu_regbank_p003_n001.o \
	$(STL_DPU)/src/r5_stl_dpu_decarm_p008_n001.o
endif
stl_dpu_asm_objs += \
	$(STL_DPU)/src/r5_stl_dpu_mac_p002_n004_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_alu_p004_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_alu_p005_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_alu_p006_n002_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_cp15_p007_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_decarm_p009_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_decthumb_p010_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_cc_p011_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_dualissue_p012_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_ldrstr_p013_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_thumb_p014_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_cpsr_p015_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_data.o \
	$(STL_DPU)/src/r5_stl_dpu_common_func_asm.o
ifeq ($(MCU_COMPILER_CHOOSE), ARMCLANG)
stl_dpu_asm_objs += \
	$(STL_DPU)/src/r5_stl_dpu_div_p001_n002_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_regbank_p003_n001_asm.o \
	$(STL_DPU)/src/r5_stl_dpu_decarm_p008_n001_asm.o
endif

ifeq ($(strip $(VFP_PRESENT)), TRUE)
STL_FPU             = $(STL_HOME)/stl_fpu
#stl_fpu_objs       := $(patsubst %.c, %.o, $(wildcard $(STL_FPU)/src/*.c))
#stl_fpu_asm_objs   += $(patsubst %.S, %.o, $(wildcard $(STL_FPU)/src/*.S))
stl_fpu_objs        := \
	$(STL_FPU)/src/r5_stl_fpu_common_func.o \
	$(STL_FPU)/src/r5_stl_fpu_dpvcvt_p013_n002.o \
	$(STL_FPU)/src/r5_stl_fpu_dpvdiv_p010_n002.o \
	$(STL_FPU)/src/r5_stl_fpu_dpvmlsa_p012_n002.o \
	$(STL_FPU)/src/r5_stl_fpu_dpvmul_p011_n002.o \
	$(STL_FPU)/src/r5_stl_fpu_fpreg_p009_n001.o \
	$(STL_FPU)/src/r5_stl_fpu_regbank_p004_n001.o \
	$(STL_FPU)/src/r5_stl_fpu_regbank_p005_n002.o \
	$(STL_FPU)/src/r5_stl_fpu_spnan_p007_n001.o \
	$(STL_FPU)/src/r5_stl_fpu_spvcvt_p006_n001.o \
	$(STL_FPU)/src/r5_stl_fpu_spvdiv_p001_n002.o \
	$(STL_FPU)/src/r5_stl_fpu_spvmlsa_p003_n001.o \
	$(STL_FPU)/src/r5_stl_fpu_spvmul_p002_n001.o \
	$(STL_FPU)/src/r5_stl_fpu_spvmul_p008_n002.o
stl_fpu_asm_objs    += \
	$(STL_FPU)/src/r5_stl_fpu_common_func_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_data.o \
	$(STL_FPU)/src/r5_stl_fpu_dpvcvt_p013_n002_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_dpvdiv_p010_n002_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_dpvmlsa_p012_n002_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_dpvmul_p011_n002_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_fpreg_p009_n001_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_regbank_p004_n001_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_regbank_p005_n002_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_spnan_p007_n001_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_spvcvt_p006_n001_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_spvdiv_p001_n002_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_spvmlsa_p003_n001_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_spvmul_p002_n001_asm.o \
	$(STL_FPU)/src/r5_stl_fpu_spvmul_p008_n002_asm.o
endif

OBJS     +=  $(shared_objs) $(shared_asm_objs) $(scheduler_objs) $(LIST_DIR)/r5_stl_scheduler_list.o $(scheduler_asm_objs)  $(stl_dpu_objs) $(stl_dpu_asm_objs)
ifeq ($(strip $(VFP_PRESENT)), TRUE)
OBJS     +=  $(stl_fpu_objs) $(stl_fpu_asm_objs)
endif

CPPFLAGS += -I $(SHARED)/inc  -I $(SCHEDULER)/inc  -I $(LIST_DIR) -I $(STL_DPU)/inc
ifeq ($(strip $(VFP_PRESENT)), TRUE)
CPPFLAGS += -I $(STL_FPU)/inc
endif

endif