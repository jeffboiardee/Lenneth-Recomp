#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithImageData @ 0x3bd850

void __thiscall thunk_0x3bd850(Image *self,uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_initWithImageData_00bb24b8, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bd850(0x2bd850UL, (void *)static_cast<void (*)(Image *, uchar *, long)>(&thunk_0x3bd850));
