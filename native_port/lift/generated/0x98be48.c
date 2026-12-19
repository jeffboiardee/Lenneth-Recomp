#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098be48 @ 0x98be48

void FUN_0098be48(void) LIFT_C_LABEL("FUN_0098be48");
void FUN_0098be48(void)

{
  undefined8 *in_x3;
  
  *in_x3 = (undefined8)(0);
  return;
}


static lift_fn_register lift_reg_FUN_0098be48(0x88be48UL, (void *)static_cast<void (*)()>(&FUN_0098be48));
