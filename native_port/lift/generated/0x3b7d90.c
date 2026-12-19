#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// deleteTexture @ 0x3b7d90

void thunk_0x3b7d90(uint param_1)

{
  lift_icall((void *)&PTR_deleteTexture_00baf758, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7d90(0x2b7d90UL, (void *)static_cast<void (*)(uint)>(&thunk_0x3b7d90));
