#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith4fv @ 0x3b5d10

void __thiscall
thunk_0x3b5d10(GLProgram *self,int param_1,float *param_2,uint param_3)

{
  lift_icall((void *)&PTR_setUniformLocationWith4fv_00bae718, self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5d10(0x2b5d10UL, (void *)static_cast<void (*)(GLProgram *, int, float *, uint)>(&thunk_0x3b5d10));
