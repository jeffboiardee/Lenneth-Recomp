#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithTGAData @ 0x3bc810

void __thiscall thunk_0x3bc810(Image *self,sImageTGA *param_1)

{
  lift_icall((void *)&PTR_initWithTGAData_00bb1c98, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bc810(0x2bc810UL, (void *)static_cast<void (*)(Image *, sImageTGA *)>(&thunk_0x3bc810));
