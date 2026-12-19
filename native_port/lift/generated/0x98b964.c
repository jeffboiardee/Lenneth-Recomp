#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098b964 @ 0x98b964

void FUN_0098b964(long param_1) LIFT_C_LABEL("FUN_0098b964");
void FUN_0098b964(long param_1)

{
  long in_x4;
  uint *in_x5;
  long lVar1;
  
  lVar1 = *(long *)(param_1 + 600);
  lift_icall((void *)(*(long *)(param_1 + 0x280) + 8), (param_1 + 0x280));
  lift_icall((void *)(*(long *)(param_1 + 0x290) + 8), param_1,*(undefined8 *)(lVar1 + 0x18),in_x4 + (ulong)*in_x5 * 8,0);
  *in_x5 = *in_x5;
  return;
}


static lift_fn_register lift_reg_FUN_0098b964(0x88b964UL, (void *)static_cast<void (*)(long)>(&FUN_0098b964));
