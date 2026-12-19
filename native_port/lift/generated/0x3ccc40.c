#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3ccc40

void __thiscall lift_c_cocos2d_GLProgramCache_init__0x3ccc40(GLProgramCache *self);
void __thiscall lift_c_cocos2d_GLProgramCache_init__0x3ccc40(GLProgramCache *self)

{
  lift_icall((void *)&PTR_init_00bb9eb0, self);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_GLProgramCache_init__0x3ccc40(0x2ccc40UL, reinterpret_cast<void *>(&lift_c_cocos2d_GLProgramCache_init__0x3ccc40));
