#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getValue @ 0x3c7d40

void __thiscall
thunk_0x3c7d40(Configuration *self,void *param_1,Value *param_2)

{
  lift_icall((void *)&PTR_getValue_00bb7730, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7d40(0x2c7d40UL, (void *)static_cast<void (*)(Configuration *, void *, Value *)>(&thunk_0x3c7d40));
