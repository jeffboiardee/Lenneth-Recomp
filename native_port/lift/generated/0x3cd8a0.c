#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Value @ 0x3cd8a0

void __thiscall thunk_0x3cd8a0(Value *self,char *param_1)

{
  lift_icall((void *)&PTR_Value_00bba4e0, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd8a0(0x2cd8a0UL, (void *)static_cast<void (*)(Value *, char *)>(&thunk_0x3cd8a0));
