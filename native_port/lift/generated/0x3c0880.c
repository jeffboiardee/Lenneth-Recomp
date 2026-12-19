#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// apply @ 0x3c0880

void __thiscall thunk_0x3c0880(UniformValue *self)

{
  lift_icall((void *)&PTR_apply_00bb3cd0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0880(0x2c0880UL, (void *)static_cast<void (*)(UniformValue *)>(&thunk_0x3c0880));
