#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// invalidateStateCache @ 0x3c2670

void lift_c_cocos2d_GL_invalidateStateCache__0x3c2670(void);
void lift_c_cocos2d_GL_invalidateStateCache__0x3c2670(void)

{
  lift_icall((void *)&PTR_invalidateStateCache_00bb4bc8);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_GL_invalidateStateCache__0x3c2670(0x2c2670UL, reinterpret_cast<void *>(&lift_c_cocos2d_GL_invalidateStateCache__0x3c2670));
