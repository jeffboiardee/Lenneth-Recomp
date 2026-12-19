#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith4f @ 0x3c59d0

void __thiscall
thunk_0x3c59d0(GLProgram *self,int param_1,float param_2,float param_3,float param_4,float param_5)

{
  lift_icall((void *)&PTR_setUniformLocationWith4f_00bb6578, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c59d0(0x2c59d0UL, (void *)static_cast<void (*)(GLProgram *, int, float, float, float, float)>(&thunk_0x3c59d0));
