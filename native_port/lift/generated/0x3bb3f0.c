#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bind @ 0x3bb3f0

void __thiscall thunk_0x3bb3f0(Pass *self,Mat4 *param_1,bool param_2)

{
  lift_icall((void *)&PTR_bind_00bb1288, self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb3f0(0x2bb3f0UL, (void *)static_cast<void (*)(Pass *, Mat4 *, bool)>(&thunk_0x3bb3f0));
