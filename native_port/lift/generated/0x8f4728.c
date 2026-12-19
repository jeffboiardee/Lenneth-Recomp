#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_008f4728 @ 0x8f4728

void FUN_008f4728(undefined8 param_1,long param_2,long param_3) LIFT_C_LABEL("FUN_008f4728");
void FUN_008f4728(undefined8 param_1,long param_2,long param_3)

{
  code *pcVar1;
  
  if (*(void **)(param_2 + 0x10) != (void *)0x0) {
    lift_icall((void *)(param_2 + 0x10), param_2);
  }
  pcVar1 = (code *)(*(void **)(*(long *)(param_3 + 0x18) + 0x78));
  if (pcVar1 != (void *)0x0) {
    lift_fcall((unsigned long)((unsigned long)pcVar1), param_2);
  }
  ft_mem_free(param_1,*(undefined8 *)(param_2 + 0x50));
  *(undefined8 *)(param_2 + 0x50) = 0;
  ft_mem_free(param_1,param_2);
  return;
}


static lift_fn_register lift_reg_FUN_008f4728(0x7f4728UL, (void *)static_cast<void (*)(undefined8, long, long)>(&FUN_008f4728));
