#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_alloc_quant_table @ 0x981bdc

void lift_c_jpeg_alloc_quant_table(long param_1) LIFT_C_LABEL("jpeg_alloc_quant_table");
void lift_c_jpeg_alloc_quant_table(long param_1)

{
  long lVar1;
  
  lVar1 = lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,0,0x84);
  *(undefined4 *)(lVar1 + 0x80) = 0;
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_alloc_quant_table_881bdc(0x881bdcUL, (void *)static_cast<void (*)(long)>(&lift_c_jpeg_alloc_quant_table));
