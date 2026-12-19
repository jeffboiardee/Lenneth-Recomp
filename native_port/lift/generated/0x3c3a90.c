#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindTexture2DN @ 0x3c3a90

void thunk_0x3c3a90(uint param_1,uint param_2)

{
  lift_icall((void *)&PTR_bindTexture2DN_00bb55d8, param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c3a90(0x2c3a90UL, (void *)static_cast<void (*)(uint, uint)>(&thunk_0x3c3a90));
