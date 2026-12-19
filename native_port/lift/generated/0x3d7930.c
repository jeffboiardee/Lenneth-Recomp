#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithPVRv3Data @ 0x3d7930

void __thiscall thunk_0x3d7930(Image *self,uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_initWithPVRv3Data_00bbf528, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7930(0x2d7930UL, (void *)static_cast<void (*)(Image *, uchar *, long)>(&thunk_0x3d7930));
