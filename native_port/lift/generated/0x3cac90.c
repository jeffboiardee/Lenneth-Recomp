#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3cac90 @ 0x3cac90

void thunk_0x3cac90(void)

{
  lift_icall((void *)&PTR_FT_Lookup_Renderer_00bb8ed8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cac90(0x2cac90UL, (void *)static_cast<void (*)()>(&thunk_0x3cac90));
