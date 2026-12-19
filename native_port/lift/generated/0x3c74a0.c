#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// calculateMaxItems @ 0x3c74a0

void __thiscall thunk_0x3c74a0(AtlasNode *self)

{
  lift_icall((void *)&PTR_calculateMaxItems_00bb72e0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c74a0(0x2c74a0UL, (void *)static_cast<void (*)(AtlasNode *)>(&thunk_0x3c74a0));
