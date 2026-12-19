#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3c84a0 @ 0x3c84a0

void thunk_0x3c84a0(void *param_1,int param_2,int param_3,void *param_4,bool param_5)

{
  lift_icall((void *)&PTR_PVRTDecompressPVRTC_00bb7ae0, param_1,param_2,param_3,param_4,param_5);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c84a0(0x2c84a0UL, (void *)static_cast<void (*)(void *, int, int, void *, bool)>(&thunk_0x3c84a0));
