#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith3f @ 0x3c2140

void __thiscall
thunk_0x3c2140(GLProgram *self,int param_1,float param_2,float param_3,float param_4)

{
  lift_icall((void *)&PTR_setUniformLocationWith3f_00bb4930, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2140(0x2c2140UL, (void *)static_cast<void (*)(GLProgram *, int, float, float, float)>(&thunk_0x3c2140));
