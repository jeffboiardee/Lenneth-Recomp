#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_alloc_huff_table @ 0x981c04

void lift_c_jpeg_alloc_huff_table(long param_1) LIFT_C_LABEL("jpeg_alloc_huff_table");
void lift_c_jpeg_alloc_huff_table(long param_1)

{
  long lVar1;
  
  lVar1 = lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,0,0x118);
  *(undefined4 *)(lVar1 + 0x114) = 0;
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_alloc_huff_table_881c04(0x881c04UL, (void *)static_cast<void (*)(long)>(&lift_c_jpeg_alloc_huff_table));
