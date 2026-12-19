#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getContentSize @ 0x3c6170

void __thiscall thunk_0x3c6170(Texture2D *self)

{
  lift_icall((void *)&PTR_getContentSize_00bb6948, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6170(0x2c6170UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3c6170));
