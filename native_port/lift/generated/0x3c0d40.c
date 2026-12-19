#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithString @ 0x3c0d40

void __thiscall
thunk_0x3c0d40(Texture2D *self,char *param_1,FontDefinition *param_2)

{
  lift_icall((void *)&PTR_initWithString_00bb3f30, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0d40(0x2c0d40UL, (void *)static_cast<void (*)(Texture2D *, char *, FontDefinition *)>(&thunk_0x3c0d40));
