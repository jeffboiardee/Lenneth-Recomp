#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith2fv @ 0x3d0b40

void __thiscall
thunk_0x3d0b40(GLProgram *self,int param_1,float *param_2,uint param_3)

{
  lift_icall((void *)&PTR_setUniformLocationWith2fv_00bbbe30, self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d0b40(0x2d0b40UL, (void *)static_cast<void (*)(GLProgram *, int, float *, uint)>(&thunk_0x3d0b40));
