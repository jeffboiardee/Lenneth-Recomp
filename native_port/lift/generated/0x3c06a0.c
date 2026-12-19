#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addObject @ 0x3c06a0

void __thiscall thunk_0x3c06a0(AutoreleasePool *self,Ref *param_1)

{
  lift_icall((void *)&PTR_addObject_00bb3be0, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c06a0(0x2c06a0UL, (void *)static_cast<void (*)(AutoreleasePool *, Ref *)>(&thunk_0x3c06a0));
