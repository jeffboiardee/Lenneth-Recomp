#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ft_glyphslot_free_bitmap @ 0x8f445c

void ft_glyphslot_free_bitmap(long param_1)

{
  if ((*(long *)(param_1 + 0x128) == 0) || ((*(uint *)(*(long *)(param_1 + 0x128) + 8) & 1) == 0)) {
    *(undefined8 *)(param_1 + 0xa8) = 0;
    return;
  }
  ft_mem_free(*(undefined8 *)(*(long *)(param_1 + 8) + 0xb8),*(undefined8 *)(param_1 + 0xa8));
  *(undefined8 *)(param_1 + 0xa8) = 0;
  *(uint *)(*(long *)(param_1 + 0x128) + 8) = *(uint *)(*(long *)(param_1 + 0x128) + 8) & 0xfffffffe
  ;
  return;
}


static lift_fn_register lift_reg_ft_glyphslot_free_bitmap(0x7f445cUL, (void *)static_cast<void (*)(long)>(&ft_glyphslot_free_bitmap));
