#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// compileShader @ 0x3c6210

void __thiscall
thunk_0x3c6210(GLProgram *self,uint *param_1,uint param_2,char *param_3,void *param_4)

{
  lift_icall((void *)&PTR_compileShader_00bb6998, self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6210(0x2c6210UL, (void *)static_cast<void (*)(GLProgram *, uint *, uint, char *, void *)>(&thunk_0x3c6210));
