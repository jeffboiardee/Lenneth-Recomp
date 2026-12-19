#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith1i @ 0x3cc790

void __thiscall
thunk_0x3cc790(GLProgram *self,int param_1,int param_2)

{
  lift_icall((void *)&PTR_setUniformLocationWith1i_00bb9c58, self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cc790(0x2cc790UL, (void *)static_cast<void (*)(GLProgram *, int, int)>(&thunk_0x3cc790));
