#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWithMatrix4fv @ 0x3b5120

void __thiscall
thunk_0x3b5120(GLProgram *self,int param_1,float *param_2,uint param_3)

{
  lift_icall((void *)&PTR_setUniformLocationWithMatrix4fv_00bae120, self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5120(0x2b5120UL, (void *)static_cast<void (*)(GLProgram *, int, float *, uint)>(&thunk_0x3b5120));
