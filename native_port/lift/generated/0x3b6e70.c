#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith1fv @ 0x3b6e70

void __thiscall
thunk_0x3b6e70(GLProgram *self,int param_1,float *param_2,uint param_3)

{
  lift_icall((void *)&PTR_setUniformLocationWith1fv_00baefc8, self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6e70(0x2b6e70UL, (void *)static_cast<void (*)(GLProgram *, int, float *, uint)>(&thunk_0x3b6e70));
