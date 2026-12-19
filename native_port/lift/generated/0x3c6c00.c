#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith2f @ 0x3c6c00

void __thiscall
thunk_0x3c6c00(GLProgram *self,int param_1,float param_2,float param_3)

{
  lift_icall((void *)&PTR_setUniformLocationWith2f_00bb6e90, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6c00(0x2c6c00UL, (void *)static_cast<void (*)(GLProgram *, int, float, float)>(&thunk_0x3c6c00));
