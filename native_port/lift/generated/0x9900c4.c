#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0098ff60(long *param_1,uint param_2) LIFT_C_LABEL("FUN_0098ff60");
// FUN_009900c4 @ 0x9900c4

void FUN_009900c4(long param_1) LIFT_C_LABEL("FUN_009900c4");
void FUN_009900c4(long param_1)

{
  FUN_0098ff60((long *)(param_1), (uint)(1));
  FUN_0098ff60((long *)(param_1), (uint)(0));
  jpeg_free_small(param_1,*(undefined8 *)(param_1 + 8),0xa8);
  *(undefined8 *)(param_1 + 8) = 0;
  jpeg_mem_term(param_1);
  return;
}


static lift_fn_register lift_reg_FUN_009900c4(0x8900c4UL, (void *)static_cast<void (*)(long)>(&FUN_009900c4));
