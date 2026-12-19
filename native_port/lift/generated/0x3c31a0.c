#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getStaticMethodInfo @ 0x3c31a0

void thunk_0x3c31a0(JniMethodInfo_ *param_1,char *param_2,char *param_3,char *param_4)

{
  lift_icall((void *)&PTR_getStaticMethodInfo_00bb5160, param_1, param_2, param_3, param_4);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c31a0(0x2c31a0UL, (void *)static_cast<void (*)(JniMethodInfo_ *, char *, char *, char *)>(&thunk_0x3c31a0));
