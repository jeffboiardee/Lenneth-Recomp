#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDirty @ 0x3b9d00

void __thiscall thunk_0x3b9d00(void)

{
  lift_icall((void *)&PTR_setDirty_00bb0710);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9d00(0x2b9d00UL, (void *)static_cast<void (*)()>(&thunk_0x3b9d00));
