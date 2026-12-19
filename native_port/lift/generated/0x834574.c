#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// transformVector @ 0x834574

/* thunk_0x834574(float, float, float, float, cocos2d::Vec3*) const */

void __thiscall
thunk_0x834574(Mat4 *self,float param_1,float param_2,float param_3,float param_4,Vec3 *param_5)

{
  lift_icall((void *)&PTR_transformVec4_00bb4ab0, self, param_1, param_2, param_3, param_4, param_5);
  return;
}


static lift_fn_register lift_reg_thunk_0x834574(0x734574UL, (void *)static_cast<void (*)(Mat4 *, float, float, float, float, Vec3 *)>(&thunk_0x834574));
