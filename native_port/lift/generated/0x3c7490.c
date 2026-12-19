#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithS3TCData @ 0x3c7490

void __thiscall thunk_0x3c7490(Image *self,uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_initWithS3TCData_00bb72d8, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7490(0x2c7490UL, (void *)static_cast<void (*)(Image *, uchar *, long)>(&thunk_0x3c7490));
