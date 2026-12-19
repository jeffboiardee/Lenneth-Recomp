#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithETCData @ 0x3bf990

void __thiscall thunk_0x3bf990(Image *self,uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_initWithETCData_00bb3558, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bf990(0x2bf990UL, (void *)static_cast<void (*)(Image *, uchar *, long)>(&thunk_0x3bf990));
