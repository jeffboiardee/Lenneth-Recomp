#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// cross @ 0x83645c

/* thunk_0x83645c(cocos2d::Vec3 const&, cocos2d::Vec3 const&, cocos2d::Vec3*) */

void thunk_0x83645c(Vec3 *param_1,Vec3 *param_2,Vec3 *param_3)

{
  lift_icall((void *)&PTR_crossVec3_00bb1420, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x83645c(0x73645cUL, (void *)static_cast<void (*)(Vec3 *, Vec3 *, Vec3 *)>(&thunk_0x83645c));
