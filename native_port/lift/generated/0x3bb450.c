#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith1f @ 0x3bb450

void __thiscall
thunk_0x3bb450(GLProgram *self,int param_1,float param_2)

{
  lift_icall((void *)&PTR_setUniformLocationWith1f_00bb12b8, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb450(0x2bb450UL, (void *)static_cast<void (*)(GLProgram *, int, float)>(&thunk_0x3bb450));
