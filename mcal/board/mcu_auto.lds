__SVC_STACK_SIZE = 0x6000;
__IRQ_STACK_SIZE = 0x1800;
__USER_STACK_SIZE = 0x200;
__FIQ_STACK_SIZE = 0x200;
__ABORT_STACK_SIZE = 0x200;
__UNDEFINED_STACK_SIZE = 0x100;
__tcmb_start = ORIGIN(MCU_TCMB);
__tcmb_end = ORIGIN(MCU_TCMB) + LENGTH(MCU_TCMB);
MEMORY
{
 VECTORS0 : ORIGIN = 0x00000000 LENGTH = 0x100
    MCU_TCMA : ORIGIN = 0x00000100 LENGTH = 0x7F00
    MCU_TCMB : ORIGIN = 0x00010000 LENGTH = 0x8000
    MCU0_ATCM : ORIGIN = 0x440000 LENGTH = 0x8000
    MCU0_BTCM : ORIGIN = 0x450000 LENGTH = 0x8000
    MCU1_ATCM : ORIGIN = 0x480000 LENGTH = 0x8000
    MCU1_BTCM : ORIGIN = 0x490000 LENGTH = 0x8000
     OCM : ORIGIN = 0x220600 LENGTH = 0x1dea00
     HSM_OCM : ORIGIN = 0x3FF000 LENGTH = 0x1000
 DDR_SHARE_MEM : ORIGIN = 0x40000000 LENGTH = 0x100000
    DDR_APP : ORIGIN = 0x40100000 LENGTH = 0x400000
}
OUTPUT_FORMAT("elf32-littlearm", "elf32-littlearm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)
SECTIONS
{
 .text :
 {
  __start = .;
  __vectors_start = .;
  *(.vectors)
  __vectors_end = .;
  /data/jenkins_node/workspace/M57/Dailybuild_m57_phase2_mp_v2.0.1/parallel_builds/demo_nor_nand_fusa/SafetyIsland/mcal/board/start.o (.text*)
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
 .crypto_hsm_protected_bss (NOLOAD) : ALIGN(0x1000)
 {
  *(.crypto_hsm_protected_bss*)
 } > HSM_OCM
 . = ORIGIN(MCU_TCMB);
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
