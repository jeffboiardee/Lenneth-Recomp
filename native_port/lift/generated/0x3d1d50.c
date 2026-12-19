#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindAttribLocation @ 0x3d1d50

void __thiscall
thunk_0x3d1d50(GLProgram *self,void *param_1,uint param_2)

{
  lift_icall((void *)&PTR_bindAttribLocation_00bbc738, self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1d50(0x2d1d50UL, (void *)static_cast<void (*)(GLProgram *, void *, uint)>(&thunk_0x3d1d50));
